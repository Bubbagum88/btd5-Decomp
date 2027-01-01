// @category Bench
// Counts analysis quality for the Ghidra benchmark. Writes one "STATS" line per metric.
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;

public class BenchStats extends GhidraScript {
    @Override
    protected void run() throws Exception {
        FunctionIterator it = currentProgram.getFunctionManager().getFunctions(true);
        java.util.Set<String> nsSet = new java.util.HashSet<>();
        int total = 0, defaultNamed = 0, inClass = 0, inNamespace = 0, thunks = 0;
        while (it.hasNext()) {
            Function f = it.next();
            total++;
            String n = f.getName();
            if (n.startsWith("FUN_") || n.startsWith("thunk_FUN_")) defaultNamed++;
            if (f.isThunk()) thunks++;
            Namespace ns = f.getParentNamespace();
            if (ns != null && !ns.isGlobal()) {
                inNamespace++; nsSet.add(ns.getName(true));
                if (ns.getSymbol() != null && ns.getSymbol().getSymbolType() == SymbolType.CLASS) inClass++;
            }
        }
        int classes = 0;
        SymbolIterator si = currentProgram.getSymbolTable().getSymbolIterator();
        while (si.hasNext()) {
            Symbol s = si.next();
            if (s.getSymbolType() == SymbolType.CLASS) classes++;
        }
        println("STATS functions_total=" + total);
        println("STATS functions_default_named=" + defaultNamed);
        println("STATS functions_named=" + (total - defaultNamed));
        println("STATS functions_in_class_namespace=" + inClass);
        println("STATS functions_in_any_namespace=" + inNamespace);
        println("STATS distinct_namespaces=" + nsSet.size());
        println("STATS thunks=" + thunks);
        println("STATS class_symbols=" + classes);
    }
}
