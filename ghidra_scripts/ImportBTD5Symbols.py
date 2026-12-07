# Import BTD5 labels produced by tools/analyze_libnative.py into the current program.
# Creates functions at .eh_frame starts, names them (Class::method namespaces), puts the
# full recovered signature in a plate comment, and labels vtables and typeinfo objects.
#
# Works with Ghidra's Jython (Python 2.7) and PyGhidra.
# @category BTD5
# @menupath Tools.BTD5.Import Symbols

import csv, os, re
from ghidra.program.model.symbol import SourceType
from ghidra.program.model.listing import CodeUnit
from ghidra.app.util import NamespaceUtils

EXPECTED_SHA256 = "1bcd20a71877ab25c0a05f0bebfd0ed6addd27c224c2f4b012865f58eb98230a"

prog = currentProgram
sha = prog.getExecutableSHA256()
if sha and sha.lower() != EXPECTED_SHA256:
    if isRunningHeadless():
        raise Exception("Aborted: program SHA-256 is not libnative.so 4.8")
    if not askYesNo("BTD5 import", "Program SHA-256 does not match libnative.so 4.8.\nImport anyway?"):
        raise Exception("Aborted: wrong binary")

_args = getScriptArgs()
folder = _args[0] if _args else askDirectory("Folder with functions.csv / vtables.csv / typeinfo.csv", "Select").getAbsolutePath()
base = prog.getImageBase().getOffset()   # ELF is linked at 0; Ghidra rebases (often 0x100000)
st = prog.getSymbolTable()
fm = prog.getFunctionManager()
listing = prog.getListing()

def addr(hexstr):
    return toAddr(base + int(hexstr, 16))

BAD = re.compile(r'[^A-Za-z0-9_:<>,~\*&\[\]\-\.]')

def qualified_name(sig):
    """'virtual bool A::B::f(int) const' -> ['A','B','f'] (templates kept, spaces stripped)."""
    head = sig.split('(')[0]
    depth, cut = 0, 0
    for i, ch in enumerate(head):          # last top-level space separates return type
        if ch == '<': depth += 1
        elif ch == '>': depth -= 1
        elif ch == ' ' and depth == 0: cut = i + 1
    q = head[cut:]
    parts, depth, cur = [], 0, ''
    i = 0
    while i < len(q):
        if q[i] == '<': depth += 1
        elif q[i] == '>': depth -= 1
        if depth == 0 and q[i:i+2] == '::':
            parts.append(cur); cur = ''; i += 2; continue
        cur += q[i]; i += 1
    parts.append(cur)
    return [BAD.sub('_', p) for p in parts if p]

def name_at(a, parts, comment=None):
    ns = prog.getGlobalNamespace()
    if len(parts) > 1:
        ns = NamespaceUtils.createNamespaceHierarchy("::".join(parts[:-1]), None, prog, SourceType.ANALYSIS)
    f = fm.getFunctionAt(a)
    if f is None:
        f = createFunction(a, None)
    if f is not None:
        f.setParentNamespace(ns)
        f.setName(parts[-1], SourceType.ANALYSIS)
    else:
        st.createLabel(a, parts[-1], ns, SourceType.ANALYSIS)
    if comment:
        cu = listing.getCodeUnitAt(a)
        if cu: cu.setComment(CodeUnit.PLATE_COMMENT, comment)

n_f = n_v = n_t = 0
with open(os.path.join(folder, "functions.csv")) as fh:
    rows = list(csv.DictReader(fh))
monitor.initialize(len(rows))
for r in rows:
    (getattr(monitor, 'checkCancelled', None) or monitor.checkCanceled)(); monitor.incrementProgress(1)
    a = addr(r["addr"])
    if not r["name"]:
        if fm.getFunctionAt(a) is None:
            createFunction(a, None)
        continue
    if r["source"] == "pretty_function":
        name_at(a, qualified_name(r["name"]), r["name"])
    else:
        name_at(a, [BAD.sub('_', p) for p in r["name"].split("::")])
    n_f += 1

seen = set()
with open(os.path.join(folder, "vtables.csv")) as fh:
    for r in csv.DictReader(fh):
        key = r["addr_point"]
        if key in seen: continue
        seen.add(key)
        cls = BAD.sub('_', r["class"].replace("::", "__"))
        suffix = "" if r["offset_to_top"] == "0" else "_off%s" % r["offset_to_top"].lstrip('-')
        st.createLabel(addr(key), "vtable_%s%s" % (cls, suffix), SourceType.ANALYSIS); n_v += 1

with open(os.path.join(folder, "typeinfo.csv")) as fh:
    for r in csv.DictReader(fh):
        st.createLabel(addr(r["addr"]), "typeinfo_%s" % BAD.sub('_', r["name"].replace("::", "__")),
                       SourceType.ANALYSIS); n_t += 1

mp = os.path.join(folder, "manual.csv")
n_m = 0
if os.path.exists(mp):
    with open(mp) as fh:
        for r in csv.DictReader(fh):
            name_at(addr(r["addr"]), [BAD.sub('_', p) for p in r["name"].split("::")],
                    "manual: %s" % r.get("level", "")); n_m += 1
gp = os.path.join(folder, "gameplay.csv")
if os.path.exists(gp):
    with open(gp) as fh:
        for r in csv.DictReader(fh):
            cu = listing.getCodeUnitAt(addr(r["addr"]))
            if cu:
                cu.setComment(CodeUnit.PRE_COMMENT, "GAMEPLAY: %s | fires %s | modloader %s | %s confidence | %s" % (
                    r["role"], r["fires"], r["td5_modloader_equivalent"], r["confidence"], r["evidence"]))
print("BTD5 import: %d manual names applied" % n_m)
print("BTD5 import: %d functions named, %d vtables, %d typeinfo labels" % (n_f, n_v, n_t))
