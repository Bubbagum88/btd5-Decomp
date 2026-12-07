# Ghidra scripts

- `ImportBTD5Symbols.py` — imports `symbols/<build>/{functions,vtables,typeinfo}.csv`
  (from `tools/analyze_libnative.py`): creates functions, applies `Class::method` names
  in namespaces, full signatures as plate comments, labels vtables/typeinfo. Handles
  Ghidra's image-base shift. Checks the program SHA-256 first.

Planned: `ExportLabels` (round-trip your manual names back to CSV so work is shareable
without committing a Ghidra project).
