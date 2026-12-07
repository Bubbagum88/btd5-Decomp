// Decompile every function in the listed classes; one .c file per class.
// Output is derived from the game binary: keep it local (decompiled/ is gitignored).
// Native Java GhidraScript: no PyGhidra needed.
// Headless: -postScript DumpDecompiled.java <outDir> <Class1,Class2,...>   (or re:<regex>)
// Classes may be given as one comma list or as separate arguments (cmd.exe splits "A,B" into two).
// Plain names only on Windows: cmd.exe treats | ^ & < > as operators even inside quotes.
// @category BTD5

import java.io.*;
import java.nio.charset.StandardCharsets;
import java.util.*;
import java.util.regex.Pattern;

import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileOptions;
import ghidra.app.decompiler.DecompileResults;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
import ghidra.program.model.symbol.Namespace;

public class DumpDecompiled extends GhidraScript {

    @Override
    protected void run() throws Exception {
        String[] args = getScriptArgs();
        File outDir;
        String filter;
        if (args.length >= 2) {
            outDir = new File(args[0]);
            // cmd.exe (analyzeHeadless.bat) splits on commas as well as spaces, so
            // "A,B,C" arrives as three arguments: treat everything after the folder as classes.
            filter = String.join(",", java.util.Arrays.copyOfRange(args, 1, args.length));
        } else {
            outDir = askDirectory("Output folder for .c files", "Select");
            filter = askString("Classes", "Comma-separated class names, or re:<regex>", "CBloon,CBloonManager");
        }
        outDir.mkdirs();

        Pattern rx = filter.startsWith("re:") ? Pattern.compile(filter.substring(3)) : null;
        Set<String> classes = new HashSet<>();
        if (rx == null) for (String c : filter.split(",")) if (!c.trim().isEmpty()) classes.add(c.trim());

        Map<String, List<Function>> byClass = new TreeMap<>();
        for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
            if (!wanted(f, rx, classes)) continue;
            String cls = f.getParentNamespace().getName(true).replace("::", "__");
            byClass.computeIfAbsent(cls.isEmpty() ? "global" : cls, k -> new ArrayList<>()).add(f);
        }

        DecompInterface ifc = new DecompInterface();
        ifc.setOptions(new DecompileOptions());
        ifc.openProgram(currentProgram);
        long base = currentProgram.getImageBase().getOffset();

        int total = 0, failed = 0;
        int all = byClass.values().stream().mapToInt(List::size).sum();
        monitor.initialize(all);
        for (Map.Entry<String, List<Function>> e : byClass.entrySet()) {
            String fname = e.getKey().replaceAll("[^A-Za-z0-9_.-]", "_");
            if (fname.length() > 120) fname = fname.substring(0, 120);
            try (Writer w = new OutputStreamWriter(new FileOutputStream(new File(outDir, fname + ".c")), StandardCharsets.UTF_8)) {
                List<Function> fs = e.getValue();
                fs.sort(Comparator.comparingLong(f -> f.getEntryPoint().getOffset()));
                for (Function f : fs) {
                    monitor.checkCancelled();
                    monitor.incrementProgress(1);
                    w.write(String.format("/* %s  @ %s  (image offset 0x%x) */%n", f.getName(true), f.getEntryPoint(),
                            f.getEntryPoint().getOffset() - base));
                    DecompileResults res = ifc.decompileFunction(f, 120, monitor);
                    if (res != null && res.decompileCompleted()) w.write(res.getDecompiledFunction().getC());
                    else { w.write("/* decompile failed: " + (res == null ? "no result" : res.getErrorMessage()) + " */\n"); failed++; }
                    w.write("\n");
                    total++;
                }
            }
        }
        ifc.dispose();
        println(String.format("DumpDecompiled: %d functions (%d failed) in %d files -> %s", total, failed, byClass.size(), outDir));
    }

    private static boolean wanted(Function f, Pattern rx, Set<String> classes) {
        if (rx != null) return rx.matcher(f.getName(true)).find();
        Namespace ns = f.getParentNamespace();
        while (ns != null && !ns.isGlobal()) {
            if (classes.contains(ns.getName())) return true;
            ns = ns.getParentNamespace();
        }
        return false;
    }
}
