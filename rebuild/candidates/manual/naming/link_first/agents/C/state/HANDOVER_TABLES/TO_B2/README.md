# Functions whose home has another name than its callers use (measured on FullDecomp-C e1661122d8)

Made by diffnames.py and namesplit.py from self_symbols.tsv, reloc_bindings.tsv and the names in the three PDBs. `??_G` against `??_E` is left out: that is no fault.

| File | Addresses | What it is |
|---|---|---|
| HOME_WRONG.tsv | 581 | the home has a name that no PDB has, and at least one caller uses a PDB name |
| CALLER_WRONG.tsv | 358 | the home has a PDB name, a caller uses another name |
| BOTH_PDB.tsv | 8 | both are PDB names |
| NEITHER.tsv | 1751 | neither is a PDB name |

A caller's PDB name is a hint, not a proof: some callers have a wrong name (for example 0x00406770, 0x0043F450), and short bodies can be shared by several functions. The place, the source lines (srclines.py), the callers in Fable.exe and the body decide. agents/A/WIP/ED4/DOUBLE_NAMES has account A's plan for the same addresses, with a basis for each name.
