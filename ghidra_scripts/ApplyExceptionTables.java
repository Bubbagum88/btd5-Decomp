// Apply C++ exception tables from <game>/symbols/<build>/eh_callsites.csv (made by tools/eh_tables.py).
//
// Run it as a -preScript, i.e. BEFORE auto-analysis. It:
//   1. turns off Ghidra's "GCC Exception Handlers" analyzer for this program: that analyzer mis-decodes
//      call-site tables in the DW_EH_PE_udata4 encoding and computes landing pads inside the exception
//      tables themselves ("Failed to disassemble at ..." / "Function body does not contain the landing
//      pad"). Monkey City 1.13 uses that encoding for every LSDA, BTD5 4.8 for 173 of them;
//   2. disassembles every function entry and every landing pad (handlers are only reached by unwinding,
//      so normal flow never finds them);
//   3. creates each function with its full .eh_frame extent as the body, so handlers are inside it;
//   4. marks each call site "try { ... CatchHandler @ <pad> }" and each pad "catch handler" in comments,
//      in the same style as Ghidra's own analyzer.
//
// Headless: -preScript ApplyExceptionTables.java <game>/symbols/<build>
// @category Bloons
import java.io.BufferedReader;
import java.io.File;
import java.io.FileReader;
import java.util.HashMap;
import java.util.LinkedHashMap;
import java.util.Map;

import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.address.AddressSet;
import ghidra.program.model.listing.Function;

public class ApplyExceptionTables extends GhidraScript {

    @Override
    protected void run() throws Exception {
        String[] args = getScriptArgs();
        File folder = args.length > 0 ? new File(args[0])
                : askDirectory("Folder with eh_callsites.csv", "Select");
        File csv = new File(folder, "eh_callsites.csv");
        if (!csv.exists()) {
            printerr("Aborted: " + csv + " is missing (run tools/eh_tables.py first)");
            return;
        }
        long base = currentProgram.getImageBase().getOffset();   // ELF linked at 0; Ghidra rebases

        // 1. Ghidra's own pass produces wrong landing pads for udata4 call-site tables.
        setAnalysisOption(currentProgram, "GCC Exception Handlers", "false");

        Map<Long, Long> funcSize = new LinkedHashMap<>();
        Map<Long, StringBuilder> tryComments = new HashMap<>();
        Map<Long, StringBuilder> padComments = new HashMap<>();
        int sites = 0;
        try (BufferedReader r = new BufferedReader(new FileReader(csv))) {
            String line = r.readLine();                           // header
            while ((line = r.readLine()) != null) {
                String[] c = line.split(",", -1);
                if (c.length < 6) {
                    continue;
                }
                long func = Long.decode(c[0]);
                funcSize.put(func, Long.parseLong(c[1]));
                sites++;
                if (c[4].isEmpty()) {
                    continue;                                     // unwinds only, no handler here
                }
                long cs = Long.decode(c[2]);
                long len = Long.parseLong(c[3]);
                long pad = Long.decode(c[4]);
                tryComments.computeIfAbsent(cs, k -> new StringBuilder()).append(String.format(
                        "try { // try from %08x to %08x has its CatchHandler @ %08x (action %s)\n",
                        base + cs, base + cs + len - 1, base + pad, c[5]));
                padComments.computeIfAbsent(pad, k -> new StringBuilder()).append(String.format(
                        "catch handler for calls at %08x..%08x\n", base + cs, base + cs + len - 1));
            }
        }

        // 2. code: entries and landing pads
        int padsDone = 0;
        for (long f : funcSize.keySet()) {
            disassemble(toAddr(base + f));
        }
        for (long p : padComments.keySet()) {
            if (disassemble(toAddr(base + p))) {
                padsDone++;
            }
        }

        // 3. functions with their full unwind-table extent
        int created = 0, widened = 0, clashes = 0;
        for (Map.Entry<Long, Long> e : funcSize.entrySet()) {
            Address entry = toAddr(base + e.getKey());
            AddressSet body = new AddressSet(entry, entry.add(e.getValue() - 1));
            Function fn = getFunctionAt(entry);
            try {
                if (fn == null) {
                    fn = createFunction(entry, null);
                    if (fn == null) {
                        clashes++;
                        continue;
                    }
                    created++;
                }
                if (!fn.getBody().contains(body)) {
                    fn.setBody(body.union(fn.getBody()));
                    widened++;
                }
            }
            catch (Exception ex) {                                // overlap with another function
                clashes++;
            }
        }

        // 4. comments
        for (Map.Entry<Long, StringBuilder> e : tryComments.entrySet()) {
            addComment(toAddr(base + e.getKey()), e.getValue().toString().trim());
        }
        for (Map.Entry<Long, StringBuilder> e : padComments.entrySet()) {
            addComment(toAddr(base + e.getKey()), e.getValue().toString().trim());
        }

        println(String.format("Exception tables: %d functions, %d call sites, %d landing pads (%d newly "
                + "disassembled); %d functions created, %d widened to their unwind extent, %d skipped "
                + "(overlap); GCC Exception Handlers analyzer off for this program",
                funcSize.size(), sites, padComments.size(), padsDone, created, widened, clashes));
    }

    private void addComment(Address a, String text) {
        String old = getPreComment(a);
        if (old != null && old.contains(text)) {
            return;
        }
        setPreComment(a, old == null ? text : old + "\n" + text);
    }
}
