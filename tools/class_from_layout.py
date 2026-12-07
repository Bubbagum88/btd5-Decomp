"""Attribute unnamed functions to a class from where the linker placed them.

The compiler emits each .cpp file's functions together, and Ninja Kiwi keeps one class per file,
so an unnamed function whose nearest named neighbours on both sides are methods of the same class
almost always lives in that class's file: a non-virtual method or a file-local helper.

The rule is checked on the functions whose names are already known (leave-one-out: predict each
named function from its own neighbours) and the file is only written if it holds at or above
--min-accuracy. Output: <symbols>/class_layout.csv with addr, class, left, right (the neighbours).
ImportSymbols.java names these functions <class>::fn_<addr>, so the decompile groups them by class
while the method name stays visibly unknown; a manual.csv name replaces it.

Usage: python3 -I tools/class_from_layout.py <symbols-folder> [--min-accuracy 0.97]
"""
import csv, os, re, sys

LIBRARY = re.compile(r'^(std|boost|json_spirit|Json|ticpp|TiXml|google|__cxxabiv1|__gnu_cxx)(::|$)')


def owner(name):
    """Class part of a function name, or None for free functions, templates and library code."""
    if not name:
        return None
    q = name.strip('"').split('(')[0].split(' ')[-1].lstrip('*&')
    if '<' in q or '>' in q:
        return None
    parts = q.split('::')
    if len(parts) < 2:
        return None
    cls = '::'.join(parts[:-1])
    return None if LIBRARY.match(cls) else cls


def main():
    args = sys.argv[1:]
    min_acc = 0.97
    if '--min-accuracy' in args:
        i = args.index('--min-accuracy')
        min_acc = float(args[i + 1])
        del args[i:i + 2]
    folder = args[0]
    rows = [(int(r['addr'], 16), r['name']) for r in csv.DictReader(open(os.path.join(folder, 'functions.csv')))]
    rows.sort()
    if sum(1 for _, n in rows if not n) == 0:
        sys.exit('functions.csv lists no unnamed functions: this rule needs every function start')
    named = [(a, owner(n)) for a, n in rows if n]

    ok = total = 0
    for i in range(1, len(named) - 1):
        cls, left, right = named[i][1], named[i - 1][1], named[i + 1][1]
        if cls and left and left == right:
            total += 1
            ok += cls == left
    acc = ok / total if total else 0.0
    print(f'rule check on known names: {ok}/{total} = {acc:.4f}')
    if acc < min_acc:
        sys.exit(f'accuracy below {min_acc}: not writing class_layout.csv')

    out = []
    j = 0   # index of the first named function after the current address
    for a, n in rows:
        while j < len(named) and named[j][0] < a:
            j += 1
        if n or j == 0 or j >= len(named):
            continue
        left, right = named[j - 1], named[j]
        if left[1] and left[1] == right[1]:
            out.append((a, left[1], left[0], right[0]))
    path = os.path.join(folder, 'class_layout.csv')
    with open(path, 'w', newline='') as f:
        w = csv.writer(f, lineterminator='\n')
        w.writerow(['addr', 'class', 'left', 'right'])
        for a, cls, l, r in out:
            w.writerow([hex(a), cls, hex(l), hex(r)])
    print(f'{len(out)} unnamed functions attributed to {len({c for _, c, _, _ in out})} classes -> {path}')


if __name__ == '__main__':
    main()
