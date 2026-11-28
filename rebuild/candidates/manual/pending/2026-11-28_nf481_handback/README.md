# NF481 hand-back: how to land

- **Ready: `batches/b4` only** (14 ACCEPT). `batches/ungated_b1/b2/b3` are built and prechecked but NOT gated (stopped on budget):
  do not land them. NOTES.md says how to resume. The ready batch is a land_scripted run dir: `rows/`, `orig/rows`, `orig/tests`, `head/payload.json`,
  `RESULTS.tsv` (all ACCEPT; binder rows, `; target <addr>` in the reason; old = new = the row's own self symbol), `TABLE_CHANGES.tsv`,
  `HAND_TABLE_CHANGES.tsv`, `SELF_SYMBOLS.tsv` (five columns), `UNITS.tsv` (one unit per row: no row depends on another), `evidence/`.
  `*_hold/` folders hold the rows a gate stopped (RESULTS verdict HOLD, reason in column 5); their locks are released.
- The oracle is not in the run dirs (retail bytes). Rebuild it with `recheck.py <dir> <rows>` if the lander needs it.
- No batch changes a header, so no equiv_check is needed (owner speed rule, 2026-11-25).
- No target and no table line is shared between batches. ungated_b2 is the data-pun batch (R481-1).
- **Locks:** NF481 holds exactly the 14 ACCEPT rows of b4. Release them before landing (`lock.sh NF481 <addr> release`).
- **After landing:** apply HAND_TABLE_CHANGES.tsv with apply_table.py. These are rewitness / stale-delete lines onto rows outside the
  run, proved from the compiled census in `evidence/REFS.tsv`. Then run the tracker.
