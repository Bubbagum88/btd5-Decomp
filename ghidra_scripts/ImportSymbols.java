// Import labels from <game>/symbols/<build>/ (functions, vtables, typeinfo, manual, gameplay)
// into the current program. Native Java GhidraScript: no PyGhidra needed.
// Headless: -postScript ImportSymbols.java <game>/symbols/<build>
// @category Bloons
// @menupath Tools.Bloons.Import Symbols

import java.io.*;
import java.nio.charset.StandardCharsets;
import java.nio.file.*;
import java.util.*;

import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;
import ghidra.program.model.symbol.Namespace;
import ghidra.program.model.symbol.SourceType;
import ghidra.program.model.symbol.SymbolTable;

public class ImportSymbols extends GhidraScript {

    private long base;
    private int skipped;
    /** Ghidra rejects symbol names over 2000 chars; keep ours well below that. */
    static final int MAX_PART = 200;
    private SymbolTable st;

    @Override
    protected void run() throws Exception {
        String[] args = getScriptArgs();
        File folder = args.length > 0 ? new File(args[0])
                : askDirectory("Folder with functions.csv / vtables.csv / typeinfo.csv", "Select");
        // Each symbols folder names the binary it was made from (binary.sha256). Offsets from
        // another build would land on the wrong code, so a mismatch stops the import.
        File shaFile = new File(folder, "binary.sha256");
        if (!shaFile.exists()) {
            printerr("Aborted: " + shaFile + " is missing (one line: the SHA-256 of the libnative.so these symbols are for)");
            return;
        }
        String expected = new String(java.nio.file.Files.readAllBytes(shaFile.toPath())).trim().split("\\s+")[0];
        String sha = currentProgram.getExecutableSHA256();
        if (sha != null && !sha.equalsIgnoreCase(expected)) {
            if (isRunningHeadless() || !askYesNo("Symbol import", "Program SHA-256 does not match " + shaFile + ". Import anyway?")) {
                printerr("Aborted: program SHA-256 " + sha + " does not match " + expected + " (" + shaFile + ")");
                return;
            }
        }
        base = currentProgram.getImageBase().getOffset();   // ELF linked at 0; Ghidra rebases
        st = currentProgram.getSymbolTable();

        int nf = 0, nv = 0, nt = 0, nm = 0, ng = 0;
        skipped = 0;

        List<Map<String, String>> rows = readCsv(new File(folder, "functions.csv"));
        monitor.initialize(rows.size());
        for (Map<String, String> r : rows) {
            monitor.checkCancelled();
            monitor.incrementProgress(1);
            Address a = addr(r.get("addr"));
            String name = r.get("name"), src = r.get("source");
            if (name == null || name.isEmpty()) {
                if (getFunctionAt(a) == null) createFunction(a, null);
                continue;
            }
            try {
                if ("pretty_function".equals(src)) name(a, qualifiedName(name), name);
                else name(a, splitPlain(name), null);
                nf++;
            } catch (Exception e) {
                skipped++;
                if (skipped <= 20) printerr("skipped " + r.get("addr") + " (" + e.getMessage() + ")");
            }
        }

        Set<String> seen = new HashSet<>();
        for (Map<String, String> r : readCsv(new File(folder, "vtables.csv"))) {
            String key = r.get("addr_point");
            if (!seen.add(key)) continue;
            String ott = r.get("offset_to_top");
            String suffix = "0".equals(ott) ? "" : "_off" + ott.replace("-", "");
            label(addr(key), "vtable_" + clean(r.get("class").replace("::", "__")) + suffix);
            nv++;
        }
        for (Map<String, String> r : readCsv(new File(folder, "typeinfo.csv"))) {
            label(addr(r.get("addr")), "typeinfo_" + clean(r.get("name").replace("::", "__")));
            nt++;
        }

        int nl = 0;
        File layout = new File(folder, "class_layout.csv");   // tools/class_from_layout.py
        if (layout.exists()) {
            for (Map<String, String> r : readCsv(layout)) {
                Address a = addr(r.get("addr"));
                Function f = getFunctionAt(a);
                if (f != null && f.getSymbol().getSource() != SourceType.DEFAULT) continue;   // already named
                List<String> parts = splitPlain(r.get("class"));
                String hex = r.get("addr").replaceFirst("^0x", "");
                parts.add("fn_" + hex);
                try {
                    name(a, parts, "class from code layout: between " + r.get("left") + " and " + r.get("right"));
                    nl++;
                } catch (Exception e) {
                    printerr("class layout name failed at " + r.get("addr") + ": " + e.getMessage());
                }
            }
        }

        // Hand names: manual/<area>.csv, then manual.csv.
        List<File> manuals = new ArrayList<>();
        File[] parts = new File(folder, "manual").listFiles((d, n) -> n.endsWith(".csv"));
        if (parts != null) {
            Arrays.sort(parts);
            manuals.addAll(Arrays.asList(parts));
        }
        manuals.add(new File(folder, "manual.csv"));
        for (File manual : manuals) {
            if (!manual.exists()) {
                continue;
            }
            for (Map<String, String> r : readCsv(manual)) {
                try {
                    name(addr(r.get("addr")), splitPlain(r.get("name")), "manual: " + r.getOrDefault("level", ""));
                    nm++;
                } catch (Exception e) {
                    printerr("manual name failed at " + r.get("addr") + ": " + e.getMessage());
                }
            }
        }
        File gameplay = new File(folder, "gameplay.csv");
        if (gameplay.exists()) {
            for (Map<String, String> r : readCsv(gameplay)) {
                setPreComment(addr(r.get("addr")), String.format("GAMEPLAY: %s | fires %s | modloader %s | %s confidence | %s",
                        r.get("role"), r.get("fires"), r.get("td5_modloader_equivalent"), r.get("confidence"), r.get("evidence")));
                ng++;
            }
        }
        println(String.format("Symbol import: %d functions named (%d skipped), %d placed in a class by layout, %d vtables, %d typeinfo labels, %d manual names, %d gameplay notes",
                nf, skipped, nl, nv, nt, nm, ng));
    }

    private Address addr(String hex) {
        return toAddr(base + Long.parseUnsignedLong(hex.startsWith("0x") ? hex.substring(2) : hex, 16));
    }

    private static String clean(String s) {
        return shorten(s.replaceAll("[^A-Za-z0-9_:<>,~*&\\[\\]\\-.]", "_"));
    }

    /** Huge template names (2,000+ chars) exceed Ghidra's limit: keep the head, hash the rest. */
    static String shorten(String s) {
        if (s.length() <= MAX_PART) return s;
        int lt = s.indexOf('<');
        String head = lt > 0 && lt < MAX_PART - 20 ? s.substring(0, lt) : s.substring(0, MAX_PART - 20);
        return head + "<..." + Integer.toHexString(s.hashCode()) + ">";
    }

    private static List<String> splitPlain(String name) {
        List<String> out = new ArrayList<>();
        for (String p : name.split("::")) if (!p.isEmpty()) out.add(clean(p));
        return out;
    }

    /** "virtual bool A::B::f(int) const" -> [A, B, f], template args kept, return type dropped. */
    static List<String> qualifiedName(String sig) {
        String head = sig.split("\\(", 2)[0];
        int depth = 0, cut = 0;
        for (int i = 0; i < head.length(); i++) {
            char c = head.charAt(i);
            if (c == '<') depth++;
            else if (c == '>') depth--;
            else if (c == ' ' && depth == 0) cut = i + 1;
        }
        String q = head.substring(cut).replaceFirst("^[*&]+", "");   // "T *Cls::f" -> "Cls::f"
        List<String> parts = new ArrayList<>();
        StringBuilder cur = new StringBuilder();
        depth = 0;
        for (int i = 0; i < q.length(); i++) {
            char c = q.charAt(i);
            if (c == '<') depth++;
            else if (c == '>') depth--;
            if (depth == 0 && q.startsWith("::", i)) {
                parts.add(clean(cur.toString()));
                cur.setLength(0);
                i++;
                continue;
            }
            cur.append(c);
        }
        parts.add(clean(cur.toString()));
        parts.removeIf(String::isEmpty);
        return parts;
    }

    private void name(Address a, List<String> parts, String plate) throws Exception {
        if (parts.isEmpty()) return;
        // Create each level literally: a "::" inside template arguments must not split the name.
        Namespace ns = currentProgram.getGlobalNamespace();
        for (String part : parts.subList(0, parts.size() - 1)) {
            Namespace next = st.getNamespace(part, ns);
            ns = next != null ? next : st.createNameSpace(ns, part, SourceType.ANALYSIS);
        }
        String leaf = parts.get(parts.size() - 1);
        Function f = getFunctionAt(a);
        if (f == null) f = createFunction(a, null);
        try {
            if (f != null) {
                f.setParentNamespace(ns);
                f.setName(leaf, SourceType.ANALYSIS);
            } else {
                st.createLabel(a, leaf, ns, SourceType.ANALYSIS);
            }
        } catch (Exception e) {
            // name clash (e.g. overloads sharing a vtable name): fall back to an address suffix
            String alt = leaf + "_" + Long.toHexString(a.getOffset() - base);
            if (f != null) f.setName(alt, SourceType.ANALYSIS);
            else st.createLabel(a, alt, ns, SourceType.ANALYSIS);
        }
        if (plate != null) setPlateComment(a, plate);
    }

    private void label(Address a, String name) {
        try {
            st.createLabel(a, name, SourceType.ANALYSIS);
        } catch (Exception e) {
            printerr("label failed at " + a + ": " + e.getMessage());
        }
    }

    /** Minimal RFC 4180 CSV reader (quoted fields may contain commas and doubled quotes). */
    static List<Map<String, String>> readCsv(File f) throws IOException {
        List<List<String>> recs = new ArrayList<>();
        String text = new String(Files.readAllBytes(f.toPath()), StandardCharsets.UTF_8);
        List<String> rec = new ArrayList<>();
        StringBuilder field = new StringBuilder();
        boolean q = false;
        for (int i = 0; i < text.length(); i++) {
            char c = text.charAt(i);
            if (q) {
                if (c == '"') {
                    if (i + 1 < text.length() && text.charAt(i + 1) == '"') { field.append('"'); i++; }
                    else q = false;
                } else field.append(c);
            } else if (c == '"') q = true;
            else if (c == ',') { rec.add(field.toString()); field.setLength(0); }
            else if (c == '\n' || c == '\r') {
                if (c == '\r' && i + 1 < text.length() && text.charAt(i + 1) == '\n') i++;
                rec.add(field.toString()); field.setLength(0);
                if (!(rec.size() == 1 && rec.get(0).isEmpty())) recs.add(rec);
                rec = new ArrayList<>();
            } else field.append(c);
        }
        if (field.length() > 0 || !rec.isEmpty()) { rec.add(field.toString()); recs.add(rec); }
        List<Map<String, String>> out = new ArrayList<>();
        if (recs.isEmpty()) return out;
        List<String> hdr = recs.get(0);
        for (int i = 1; i < recs.size(); i++) {
            Map<String, String> m = new HashMap<>();
            for (int j = 0; j < hdr.size(); j++) m.put(hdr.get(j), j < recs.get(i).size() ? recs.get(i).get(j) : "");
            out.add(m);
        }
        return out;
    }
}
