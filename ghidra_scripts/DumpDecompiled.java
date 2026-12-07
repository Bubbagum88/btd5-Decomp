// Decompile whole classes (plus, optionally, everything they call); one .c file per class.
// Output is derived from the game binary: keep it local (decompiled/ is gitignored).
// Native Java GhidraScript: no PyGhidra needed.
//
// Headless: -postScript DumpDecompiled.java <outDir> <token> [<token> ...]
//   ClassName   dump every function in that class (nested namespaces included)
//   0x449408    dump the function at that image offset (as in symbols/*.csv)
//   callsN      also dump functions called by the selection, N levels deep (e.g. calls2);
//               std/boost/libc++ code and external thunks are skipped
//   re:<regex>  match full function names (not usable through cmd.exe on Windows)
// Tokens may be comma- or space-separated. cmd.exe (analyzeHeadless.bat) splits on commas,
// spaces, '=' and ';', and treats | ^ & < > as operators even inside quotes, hence plain words.
// @category BTD5

import java.io.*;
import java.nio.charset.StandardCharsets;
import java.util.*;
import java.util.regex.Pattern;

import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileOptions;
import ghidra.app.decompiler.DecompileResults;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;
import ghidra.program.model.symbol.Namespace;

public class DumpDecompiled extends GhidraScript {

    static final Pattern SKIP_NS = Pattern.compile("^(std|boost|__cxxabiv1|__gnu_cxx|json_spirit|__)");

    @Override
    protected void run() throws Exception {
        String[] args = getScriptArgs();
        File outDir;
        List<String> tokens = new ArrayList<>();
        if (args.length >= 2) {
            outDir = new File(args[0]);
            for (int i = 1; i < args.length; i++) for (String t : args[i].split(",")) if (!t.trim().isEmpty()) tokens.add(t.trim());
        } else {
            outDir = askDirectory("Output folder for .c files", "Select");
            for (String t : askString("Selection", "Classes, 0x offsets, callsN, re:<regex> (comma-separated)", "CBloon,calls2").split(","))
                if (!t.trim().isEmpty()) tokens.add(t.trim());
        }
        outDir.mkdirs();

        long base = currentProgram.getImageBase().getOffset();
        Set<String> classes = new HashSet<>();
        List<Pattern> regexes = new ArrayList<>();
        Set<Long> offsets = new HashSet<>();
        int depth = 0;
        for (String t : tokens) {
            if (t.matches("calls\\d+")) depth = Integer.parseInt(t.substring(5));
            else if (t.startsWith("re:")) regexes.add(Pattern.compile(t.substring(3)));
            else if (t.matches("0x[0-9a-fA-F]+")) offsets.add(Long.parseLong(t.substring(2), 16));
            else classes.add(t);
        }

        // roots: function -> group (file) name
        Map<Function, String> group = new LinkedHashMap<>();
        for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
            String cls = classOf(f, classes);
            if (cls == null) for (Pattern p : regexes) if (p.matcher(f.getName(true)).find()) { cls = ns(f); break; }
            if (cls == null && offsets.contains(f.getEntryPoint().getOffset() - base)) cls = "selected";
            if (cls != null) group.put(f, cls);
        }

        // callees, breadth-first; each lands in "<group>__calls"
        List<Function> frontier = new ArrayList<>(group.keySet());
        for (int d = 0; d < depth; d++) {
            List<Function> next = new ArrayList<>();
            for (Function f : frontier) {
                monitor.checkCancelled();
                for (Function c : f.getCalledFunctions(monitor)) {
                    if (group.containsKey(c) || c.isExternal() || c.isThunk()) continue;
                    if (SKIP_NS.matcher(ns(c)).find() || c.getName().startsWith("operator")) continue;
                    String g = group.get(f);
                    group.put(c, g.endsWith("__calls") ? g : g + "__calls");
                    next.add(c);
                }
            }
            frontier = next;
        }

        Map<String, List<Function>> byGroup = new TreeMap<>();
        for (Map.Entry<Function, String> e : group.entrySet())
            byGroup.computeIfAbsent(e.getValue(), k -> new ArrayList<>()).add(e.getKey());

        DecompInterface ifc = new DecompInterface();
        ifc.setOptions(new DecompileOptions());
        ifc.openProgram(currentProgram);

        int total = 0, failed = 0;
        monitor.initialize(group.size());
        for (Map.Entry<String, List<Function>> e : byGroup.entrySet()) {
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
        println(String.format("DumpDecompiled: %d functions (%d failed) in %d files -> %s", total, failed, byGroup.size(), outDir));
    }

    private static String ns(Function f) {
        String n = f.getParentNamespace().getName(true);
        return n.isEmpty() || n.equals("Global") ? "global" : n.replace("::", "__");
    }

    private static String classOf(Function f, Set<String> classes) {
        Namespace ns = f.getParentNamespace();
        while (ns != null && !ns.isGlobal()) {
            if (classes.contains(ns.getName())) return ns.getName(true).replace("::", "__");
            ns = ns.getParentNamespace();
        }
        return null;
    }
}
