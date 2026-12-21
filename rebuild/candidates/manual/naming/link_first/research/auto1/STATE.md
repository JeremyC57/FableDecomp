# AUTO1 state (saved 2026-12-21 20:20 UTC)

First AUTO1 run, stopped by main at 20:17 so the research could continue on a stronger model. Its work so far:
- `PLAN.md` v2: sections 1-8 written; section 4's gate results (`GATE_P1`, `GATE_P2`) and section 9 (`R40_DETAIL`) are still placeholders.
- `MEASUREMENTS.tsv`, `PROGRESS.md` (time log), `ASSIGN.tsv` (every open address at census 39, one method each; the repo copy has the
  symbol-map and callee spellings stripped from the reason column; the full copy is `$S/auto1/ASSIGN.tsv`, scratch only).
- `tools/`: copies of `$S/auto1/tools` plus the regate runners. They hard-code `$S` paths.

Left running at the stop: `$S/auto1/work/run_regate2.sh` (gate pass 4 of pilot AUTO1_TINST_P2 with 17 rows, then P1), in the
borrowed `$S/wt_gen4` (now detached at 79e6e0b7b4 and dirty from the gate; return it clean at d99125f207 when done).
Census refresh 40 finished FINAL_OK at 70ffef6094 (18:55); r40 open 3,864 (g1 2,397, g2 1,396, g3 71).
