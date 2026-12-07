// Decompile whole classes (plus, optionally, everything they call); one .c file per class.
// Output is derived from the game binary: keep it local (decompiled/ is gitignored).
// Native Java GhidraScript: no PyGhidra needed.
//
// Headless: -postScript DumpDecompiled.java <outDir> <token> [<token> ...]
//   ClassName   dump every function in that class (nested namespaces included)
//   0x449408    dump the function at that image offset (as in symbols/*.csv); analyzeHeadless
//               hands 0x... arguments to the script as decimal, so plain decimal is accepted too
//   callsN      also dump functions called by the selection, N levels deep (e.g. calls2);
//               std/boost/libc++ code and external thunks are skipped
//   re:<regex>  match full function names (not usable through cmd.exe on Windows)
//   all         every function except third-party (std/boost/libc++abi/json_spirit) and thunks;
//               unnamed global functions go to global_0xNNN00000.c by 1 MB address range
//   threadsN    decompile on N threads (default: CPU cores - 1)
//   timeoutN    per-function decompiler timeout in seconds (default 120). Very large functions
//               (e.g. CGameProfile::Load, 22 KB of code) need more: re-run just the failures
//               with their 0x offsets and timeout1800
//   payloadN    decompiler result buffer in MB (Ghidra default 50). "Response buffer size
//               exceeded" failures (CPlayerProfileV1::InternalLoad, 46 KB of code) need more,
//               e.g. payload1024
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
        boolean all = false;
        int threads = Math.max(1, Runtime.getRuntime().availableProcessors() - 1);
        int timeout = 120;
        int payload = 0;  // 0 = keep Ghidra's default
        for (String t : tokens) {
            if (t.equals("all")) all = true;
            else if (t.matches("payload\\d+")) payload = Math.max(1, Integer.parseInt(t.substring(7)));
            else if (t.matches("timeout\\d+")) timeout = Math.max(1, Integer.parseInt(t.substring(7)));
            else if (t.matches("threads\\d+")) threads = Math.max(1, Integer.parseInt(t.substring(7)));
            else if (t.matches("calls\\d+")) depth = Integer.parseInt(t.substring(5));
            else if (t.startsWith("re:")) regexes.add(Pattern.compile(t.substring(3)));
            else if (t.matches("0x[0-9a-fA-F]+")) offsets.add(Long.parseLong(t.substring(2), 16));
            // analyzeHeadless converts 0x... script arguments to decimal before the script sees them
            else if (t.matches("\\d+")) offsets.add(Long.parseLong(t));
            else classes.add(t);
        }

        // roots: function -> group (file) name
        Map<Function, String> group = new LinkedHashMap<>();
        for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
            String cls = classOf(f, classes);
            if (cls == null) for (Pattern p : regexes) if (p.matcher(f.getName(true)).find()) { cls = ns(f); break; }
            if (cls == null && offsets.contains(f.getEntryPoint().getOffset() - base)) cls = "selected";
            if (cls == null && all && !f.isExternal() && !f.isThunk() && !SKIP_NS.matcher(ns(f)).find()) {
                cls = ns(f);
                if (cls.equals("global"))
                    cls = String.format("global_0x%08x", (f.getEntryPoint().getOffset() - base) & ~0xFFFFFL);
            }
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

        // Decompile in parallel: one DecompInterface per worker thread (the decompiler process
        // is not shared), results collected per function, then written in address order.
        List<Function> work = new ArrayList<>(group.keySet());
        java.util.concurrent.ConcurrentHashMap<Function, String> out = new java.util.concurrent.ConcurrentHashMap<>();
        java.util.concurrent.atomic.AtomicInteger failed = new java.util.concurrent.atomic.AtomicInteger();
        java.util.concurrent.atomic.AtomicInteger next = new java.util.concurrent.atomic.AtomicInteger();
        java.util.concurrent.atomic.AtomicInteger done = new java.util.concurrent.atomic.AtomicInteger();
        monitor.initialize(work.size());
        final int nThreads = Math.min(threads, Math.max(1, work.size()));
        final int decompTimeout = timeout;
        final int decompPayload = payload;
        final List<String> failedList = Collections.synchronizedList(new ArrayList<>());
        List<Thread> pool = new ArrayList<>();
        final List<Throwable> errors = java.util.Collections.synchronizedList(new ArrayList<>());
        for (int t = 0; t < nThreads; t++) {
            Thread th = new Thread(() -> {
                DecompInterface ifc = new DecompInterface();
                try {
                    DecompileOptions opts = new DecompileOptions();
                    if (decompPayload > 0) opts.setMaxPayloadMBytes(decompPayload);
                    ifc.setOptions(opts);
                    ifc.openProgram(currentProgram);
                    int i;
                    while ((i = next.getAndIncrement()) < work.size() && !monitor.isCancelled()) {
                        Function f = work.get(i);
                        StringBuilder sb = new StringBuilder();
                        sb.append(String.format("/* %s  @ %s  (image offset 0x%x) */%n", f.getName(true), f.getEntryPoint(),
                                f.getEntryPoint().getOffset() - base));
                        DecompileResults res = ifc.decompileFunction(f, decompTimeout, monitor);
                        if (res != null && res.decompileCompleted()) sb.append(res.getDecompiledFunction().getC());
                        else {
                            sb.append("/* decompile failed: " + (res == null ? "no result" : res.getErrorMessage()) + " */\n");
                            failed.incrementAndGet();
                            failedList.add(String.format("0x%x", f.getEntryPoint().getOffset() - base) + " " + f.getName(true));
                        }
                        out.put(f, sb.append("\n").toString());
                        int d = done.incrementAndGet();
                        monitor.setProgress(d);
                        if (d % 1000 == 0) println("DumpDecompiled: " + d + " / " + work.size());
                    }
                } catch (Throwable e) {
                    errors.add(e);
                } finally {
                    ifc.dispose();
                }
            }, "btd5-decompile-" + t);
            th.start();
            pool.add(th);
        }
        for (Thread th : pool) th.join();
        if (!errors.isEmpty()) throw new Exception("decompile worker failed", errors.get(0));
        monitor.checkCancelled();

        int total = 0;
        for (Map.Entry<String, List<Function>> e : byGroup.entrySet()) {
            String fname = e.getKey().replaceAll("[^A-Za-z0-9_.-]", "_");
            if (fname.length() > 120) fname = fname.substring(0, 120);
            try (Writer w = new OutputStreamWriter(new FileOutputStream(new File(outDir, fname + ".c")), StandardCharsets.UTF_8)) {
                List<Function> fs = e.getValue();
                fs.sort(Comparator.comparingLong(f -> f.getEntryPoint().getOffset()));
                for (Function f : fs) {
                    String c = out.get(f);
                    if (c != null) { w.write(c); total++; }
                }
            }
        }
        println(String.format("DumpDecompiled: %d functions (%d failed) in %d files on %d threads -> %s", total, failed.get(), byGroup.size(), nThreads, outDir));
        if (!failedList.isEmpty()) {
            Collections.sort(failedList);
            StringBuilder retry = new StringBuilder();
            for (String x : failedList) {
                println("DumpDecompiled: failed " + x);
                retry.append(retry.length() == 0 ? "" : ",").append(x.split(" ")[0]);
            }
            println("DumpDecompiled: retry with tokens " + retry + ",timeout1800,payload1024");
        }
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
