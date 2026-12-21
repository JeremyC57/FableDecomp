# AUTO1 state: finished 2026-12-21 22:35 UTC

Both research runs are done; nothing of AUTO1 is running. `PLAN.md` (v3) is final and is based on census refresh 40 (70ffef6094).

- `PLAN.md`, `MEASUREMENTS.tsv`, `PROGRESS.md` (time log).
- `ASSIGN.tsv`: all 3,864 open addresses, one method each. The repo copy has the symbol-map and callee spellings stripped from the reason
  column; the full copy is `$S/auto1/ASSIGN.tsv` (scratch only).
- `PILOT_FATE.tsv`: every pilot row and the gate step that stopped or passed it.
- `tools/`: copies of `$S/auto1/tools`. They hard-code `$S` paths. `kitscreen.py` screens a kit before its gate; `assign.py` routes rows.

No pilot kit was shipped. 31 pilot rows passed the full gate and need no ruling (generator 16, thin home 15). Any kit that lands them must be
rebuilt and re-gated on HEAD. Owner and main decisions Q1 to Q8 are in `PLAN.md` section 8.
`$S/wt_gen4` was returned clean at d99125f207.
