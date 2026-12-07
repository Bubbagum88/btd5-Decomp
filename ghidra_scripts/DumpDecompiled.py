# Decompile functions whose names match a pattern and write one .c file per class.
# Output is derived from the game binary: keep it local (decompiled/ is gitignored).
#
# Headless:  analyzeHeadless <projDir> <projName> -process libnative.so -noanalysis
#              -postScript DumpDecompiled.py <outDir> <regex>
# GUI: run from Script Manager; you will be asked for both values.
# @category BTD5
import os, re
from ghidra.app.decompiler import DecompInterface, DecompileOptions
from ghidra.util.task import ConsoleTaskMonitor

args = getScriptArgs()
if len(args) >= 2:
    out_dir, pattern = args[0], args[1]
else:
    out_dir = askDirectory("Output folder for .c files", "Select").getAbsolutePath()
    pattern = askString("Function filter", "Regex on full name (e.g. ^CBloon(Manager)?::)", "^CBloon::")
rx = re.compile(pattern)
if not os.path.isdir(out_dir):
    os.makedirs(out_dir)

ifc = DecompInterface()
ifc.setOptions(DecompileOptions())
ifc.openProgram(currentProgram)
mon = ConsoleTaskMonitor()

by_class = {}
for f in currentProgram.getFunctionManager().getFunctions(True):
    full = f.getName(True)
    if rx.search(full):
        by_class.setdefault(f.getParentNamespace().getName(True).replace("::", "__") or "global", []).append(f)

total = 0
for cls, funcs in sorted(by_class.items()):
    path = os.path.join(out_dir, re.sub(r'[^A-Za-z0-9_.-]', '_', cls)[:120] + ".c")
    fh = open(path, "w")
    for f in sorted(funcs, key=lambda x: x.getEntryPoint().getOffset()):
        res = ifc.decompileFunction(f, 120, mon)
        fh.write("/* %s  @ %s  (image offset 0x%x) */\n" % (f.getName(True), f.getEntryPoint(),
                 f.getEntryPoint().getOffset() - currentProgram.getImageBase().getOffset()))
        if res and res.decompileCompleted():
            fh.write(res.getDecompiledFunction().getC())
        else:
            fh.write("/* decompile failed: %s */\n" % (res.getErrorMessage() if res else "no result"))
        fh.write("\n")
        total += 1
    fh.close()
print("DumpDecompiled: %d functions in %d files -> %s" % (total, len(by_class), out_dir))
