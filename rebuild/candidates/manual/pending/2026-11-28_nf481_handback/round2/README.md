# NF481 hand-back: how to land

- **Ready (round 2): `batches/b3` (21), `batches/b1` (17), `batches/b2` (10), `batches/b6` (28), `batches/b5` (16)**: 92 ACCEPT
  rows, all gated and finalized. `batches/b4` was landed by the coordinator after round 1; leave it.
- **Conditional rows** (ACCEPT only through a round-2 form or gate change; RULINGS_NEEDED.tsv). Everything else lands without a ruling:
  - R481-12 (scope-token census): b6 0041a8d0 00547160 0054c270 0057713f 0059c8f2 005c3057 005cd33f 005f4a86 005fcb10 00602e30
    0072dc70 007e9410 008d9530 00aa5720; b3 00960760.
  - R481-13 (a) link-verdict exception: all 10 rows of b2; (b) xr2 DIR32 addend: b5 00bceb40.
  - R481-8 (address-of data): b5 00403c20 0082d0d0 0099e5a0 009914e0 009a78d0. R481-9 (bodiless class after a forward
    declaration, destructor calls): b6 004554aa 0045791a 009f1540.
  If one is refused, pull its rows with their TABLE_CHANGES / HAND lines (the note column names the rows); no other row depends on them.
- Each ready batch is a land_scripted run dir:
  - `rows/`, `orig/rows`, `orig/tests`, `tests/` (a q2 test, b6 0061b5f0 only), `head/payload.json`;
  - `RESULTS.tsv`: all ACCEPT; binder rows carry `; target <addr>` in the reason; old = new = the row's own self symbol;
  - `TABLE_CHANGES.tsv`, `HAND_TABLE_CHANGES.tsv`, `SELF_SYMBOLS.tsv` (five columns), `UNITS.tsv` (one unit per row), `evidence/`.
- `*_hold/` folders hold the rows a gate stopped (RESULTS verdict HOLD, reason in column 5); their locks are released.
  `batches/PULLED.tsv` lists rows taken out (or forced to HOLD): NF281 D1 friend lines naming a stand-in, and 006be080 (R481-11).
- The oracle is not in the run dirs (retail bytes). Rebuild it with `recheck.py <dir> <rows>` if the lander needs it.
- No batch changes a header, so no equiv_check is needed (owner speed rule, 2026-11-25).
- No target and no table line is shared between batches (tools/sel481.py; checked again at hand-back).
- **Locks:** NF481 holds exactly the ACCEPT rows of the ready batches. Release them before landing (`lock.sh NF481 <addr> release`).
- **After landing:** apply HAND_TABLE_CHANGES.tsv with apply_table.py. These are rewitness / stale-delete lines onto rows outside the
  run, proved from the compiled census in `evidence/REFS.tsv`. Then run the tracker.
