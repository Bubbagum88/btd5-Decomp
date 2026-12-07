"""Decode every BTD5 map: placement mask, path graph, map settings, per-map rules.

Formats (Android 4.8; see btd5/docs/maps.md):
  <map>.mask   uint32 width, uint32 height, then RLE pairs (count byte, value byte) filling
               width*height/2 bytes. Each byte holds two 4-bit cells: even x = low nibble.
               Cell bits: 1 blocked, 2 path, 4 water, 8 set on every non-plain cell.
  DGDATA       any JSON file may be wrapped: 'DGDATA' + hex checksum + byte cipher (read_dgdata);
               battle_knot.path and brick_wall.path are.
  <map>.path   JSON {Nodes: [{Points: [[x,y]..], Flags, SpeedMult?}], Links: [{Start, End, Flags}]}
               node flags 1 entrance, 2 exit, 4 underground, 8 hidden (untargetable), 16 has SpeedMult;
               link flag 4 = jump between nodes (tunnels/crypts)
  <map>.map    JSON {Modifiers: [{type: pattern|random, ...}], Music, entryMarkers, reverseEntryMarkers}
  GameModeDefinitions/Maps/<map>.mode   per-map rules (reward; Over-Throne's WaterToCrucible ...)
  tracklist.json / coop_tracklist.json  difficulty and order

Usage:
  python3 -I tools/maps.py <Assets/JSON dir> [<more Assets/JSON dirs> ...] <out dir> [--png]
  (BTD5: one dir. Monkey City: one per track bundle, e.g. <bundle>/Assets/JSON for each AssetBundles/*.jet.)
Writes <out>/maps.json (all maps) and, with --png (needs Pillow), <out>/png/<map>.png renders
plus <out>/maps_sheet.png. Output is derived from game data: keep it out of git (data/ is ignored).
"""
import json, math, os, struct, sys

CELL_NAMES = {0x0: 'land', 0x9: 'blocked', 0xa: 'path (open)', 0xb: 'track', 0xc: 'water',
              0xd: 'water blocked', 0xe: 'water path', 0xf: 'water track'}
COLOURS = {0x0: (88, 140, 60), 0x9: (60, 60, 60), 0xa: (190, 150, 90), 0xb: (215, 185, 120),
           0xc: (60, 120, 210), 0xd: (40, 70, 120), 0xe: (120, 170, 230), 0xf: (150, 190, 240)}


def ng_crc(data):
    """Checksum used by DGDATA files (image 0x878bc0). CRC-32 polynomial, start 0, no final XOR, and
    sign-extending shifts after the first of each byte's 8 steps, so it is NOT standard CRC-32."""
    c = 0
    for b in data:
        v = (c & 0xFF) ^ b
        v = (v >> 1) ^ (0xEDB88320 if v & 1 else 0)
        for _ in range(7):
            s = v - (1 << 32) if v & 0x80000000 else v
            v = ((s >> 1) & 0xFFFFFFFF) ^ (0xEDB88320 if v & 1 else 0)
        c = (v ^ (c >> 8)) & 0xFFFFFFFF
    return c


def read_dgdata(raw):
    """Undo the DGDATA wrapper (image 0x7b3110): 'DGDATA' + 8 hex digits (checksum of the plain text)
    + CStephenEncryption ciphertext, where cipher[i] = plain[i] + 0x15 + i % 6 (mod 256).
    Files without the 'DGDATA' magic are returned unchanged, as the game does."""
    if len(raw) <= 13 or raw[:6] != b'DGDATA':
        return raw
    want = int(raw[6:14], 16)
    plain = bytes((b - 0x15 - i % 6) & 0xFF for i, b in enumerate(raw[14:]))
    if ng_crc(plain) != want:
        raise ValueError(f'DGDATA checksum mismatch ({ng_crc(plain):08x} != {want:08x})')
    return plain


def load_json(path):
    with open(path, 'rb') as f:
        return json.loads(read_dgdata(f.read()).decode('utf-8-sig'))


def load_mask(path):
    d = open(path, 'rb').read()
    w, h = struct.unpack_from('<II', d, 0)
    packed = bytearray()
    for i in range(8, len(d) - 1, 2):
        packed += bytes([d[i + 1]]) * d[i]
    cells = bytearray(w * h)
    for i, b in enumerate(packed[: (w * h + 1) // 2]):
        if 2 * i < w * h:
            cells[2 * i] = b & 0xF          # even x: low nibble (CMapMask test, 0x55571c)
        if 2 * i + 1 < w * h:
            cells[2 * i + 1] = b >> 4
    return w, h, cells


def polyline_length(pts):
    return sum(math.dist(pts[i], pts[i + 1]) for i in range(len(pts) - 1))


def routes(nodes, links):
    """Entrance-to-exit node sequences (following links; jump links counted too)."""
    out_edges = {}
    for l in links:
        out_edges.setdefault(l['Start'], []).append(l['End'])
    starts = [i for i, n in enumerate(nodes) if n.get('Flags', 0) & 1]
    found = []

    def walk(i, seq):
        if len(found) > 64:
            return
        seq = seq + [i]
        if nodes[i].get('Flags', 0) & 2 or not out_edges.get(i):
            found.append(seq)
            return
        for j in out_edges.get(i, []):
            if j not in seq:
                walk(j, seq)
    for s in starts:
        walk(s, [])
    return found


def level_file(root, name, ext):
    """BTD5 keeps each map in its own folder (LevelDefinitions/<map>/<map>.mask); Monkey City keeps
    them flat (LevelDefinitions/<map>.mask). Return whichever exists (the per-folder path if neither)."""
    nested = os.path.join(root, 'LevelDefinitions', name, name + ext)
    flat = os.path.join(root, 'LevelDefinitions', name + ext)
    return flat if not os.path.exists(nested) and os.path.exists(flat) else nested


def level_names(root):
    lv = os.path.join(root, 'LevelDefinitions')
    if not os.path.isdir(lv):
        return []
    names = {d for d in os.listdir(lv) if os.path.isdir(os.path.join(lv, d))}
    names |= {f[:-5] for f in os.listdir(lv) if f.endswith('.mask')}
    return sorted(names)


def decode(root, name):
    out = {'name': name}
    mp = level_file(root, name, '.mask')
    if os.path.exists(mp):
        w, h, cells = load_mask(mp)
        counts = {}
        for c in cells:
            counts[c] = counts.get(c, 0) + 1
        out['mask'] = {'width': w, 'height': h,
                       'cells': {CELL_NAMES.get(k, hex(k)): v for k, v in sorted(counts.items())},
                       'land_placeable_pct': round(100 * counts.get(0, 0) / (w * h), 1),
                       'water_pct': round(100 * sum(v for k, v in counts.items() if k & 4) / (w * h), 1)}
    pp = level_file(root, name, '.path')
    try:
        p = load_json(pp)
        nodes, links = p['Nodes'], p['Links']
        out['path'] = {
            'nodes': [{'points': len(n['Points']), 'length': round(polyline_length(n['Points']), 1),
                       'flags': n.get('Flags', 0), **({'speed_mult': n['SpeedMult']} if 'SpeedMult' in n else {})}
                      for n in nodes],
            'links': [[l['Start'], l['End'], l.get('Flags', 0)] for l in links],
            'entrances': sum(1 for n in nodes if n.get('Flags', 0) & 1),
            'exits': sum(1 for n in nodes if n.get('Flags', 0) & 2),
        }
        rs = routes(nodes, links)
        out['path']['route_lengths'] = sorted(round(sum(polyline_length(nodes[i]['Points']) for i in r), 1)
                                              for r in rs)
    except (OSError, ValueError, KeyError):
        out['path'] = None
    mf = level_file(root, name, '.map')
    if os.path.exists(mf):
        m = load_json(mf)
        out['modifiers'] = m.get('Modifiers', [])
        out['music'] = m.get('Music')
        out['entry_markers'] = m.get('entryMarkers')
    rules = os.path.join(root, 'GameModeDefinitions', 'Maps', name + '.mode')
    if os.path.exists(rules):
        r = load_json(rules).get('Rules', {})
        out['rules'] = {k: v for k, v in r.items() if k != 'Reward'}
        out['reward'] = r.get('Reward')
    return out


def render(root, info, path_png):
    from PIL import Image, ImageDraw
    name = info['name']
    w, h, cells = load_mask(level_file(root, name, '.mask'))
    img = Image.new('RGB', (w, h))
    img.putdata([COLOURS.get(c, (255, 0, 255)) for c in cells])
    draw = ImageDraw.Draw(img)
    try:
        p = load_json(level_file(root, name, '.path'))
        for n in p['Nodes']:
            pts = [tuple(pt) for pt in n['Points']]
            col = (220, 30, 30) if n.get('Flags', 0) & 4 == 0 else (150, 30, 150)
            if len(pts) > 1:
                draw.line(pts, fill=col, width=2)
            if n.get('Flags', 0) & 1:
                draw.ellipse([pts[0][0] - 4, pts[0][1] - 4, pts[0][0] + 4, pts[0][1] + 4], fill=(255, 255, 0))
            if n.get('Flags', 0) & 2:
                draw.rectangle([pts[-1][0] - 4, pts[-1][1] - 4, pts[-1][0] + 4, pts[-1][1] + 4], fill=(0, 0, 0))
    except (OSError, ValueError, KeyError):
        pass
    img.save(path_png)
    return img


def main():
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    roots, outdir = args[:-1], args[-1]      # several roots: e.g. one per Monkey City bundle
    png = '--png' in sys.argv
    os.makedirs(outdir, exist_ok=True)
    tracks = {}
    for root in roots:
        for tl, mode in (('tracklist.json', 'single'), ('coop_tracklist.json', 'coop')):
            p = os.path.join(root, tl)
            if os.path.exists(p):
                for i, t in enumerate(load_json(p).get('Tracks', [])):
                    tracks.setdefault(t[1], {})[mode] = {'difficulty': t[0], 'order': i, 'raw': t}
    maps, root_of = [], {}
    for root in roots:
        for n in level_names(root):
            info = decode(root, n)
            info['tracklist'] = tracks.get(n, {})
            info['source'] = root
            maps.append(info)
            root_of[n] = root
    json.dump(maps, open(os.path.join(outdir, 'maps.json'), 'w'), indent=1)
    print(f'{len(maps)} maps -> {os.path.join(outdir, "maps.json")}')
    if png:
        from PIL import Image
        pdir = os.path.join(outdir, 'png')
        os.makedirs(pdir, exist_ok=True)
        thumbs = []
        for info in maps:
            if 'mask' in info:
                thumbs.append((info['name'], render(root_of[info['name']], info, os.path.join(pdir, info['name'] + '.png'))))
        cols, tw, th = 10, 240, 160
        sheet = Image.new('RGB', (cols * tw, math.ceil(len(thumbs) / cols) * (th + 14)), (255, 255, 255))
        from PIL import ImageDraw
        d = ImageDraw.Draw(sheet)
        for i, (n, im) in enumerate(thumbs):
            x, y = (i % cols) * tw, (i // cols) * (th + 14)
            sheet.paste(im.resize((tw, th)), (x, y + 14))
            d.text((x + 2, y + 1), n, fill=(0, 0, 0))
        sheet.save(os.path.join(outdir, 'maps_sheet.png'))
        print(f'{len(thumbs)} renders -> {pdir}, sheet -> maps_sheet.png')


if __name__ == '__main__':
    main()
