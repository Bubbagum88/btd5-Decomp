# Ghidra scripts

Planned:
- `ApplyRttiNames` — run Ghidra's `RecoverClassesFromRTTIScript`, then export the
  recovered class/vtable names to `symbols/`.
- `NameFromPrettyFunction` — find `__PRETTY_FUNCTION__` strings and name the
  functions that reference them.
- `ImportLabels` / `ExportLabels` — round-trip `symbols/*.csv` (address, name, type)
  so work is shareable without committing a Ghidra project.

Always verify the library SHA-256 (see repo README) before importing labels.
