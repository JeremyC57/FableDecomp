# DEF76 tools hand-back: QUEUE_STATUS uses the resolved self symbol (RN75-2). No rows.

Base: wt_T1B2 at 02a2b04326. Tracker run in a symlink sandbox (tools/trk.py), no git (shim), nothing written outside the agent dir.

Two patches against `tools/decomp_pipeline/naming_status.py` (apply one, `patch -p1`):

| patch | self name used for a queue line | closed | partial | open | no_binding | lines that get worse |
|---|---|---:|---:|---:|---:|---|
| (before) | raw `// Leaf:` text | 7306 | 2606 | 1208 | 201 | - |
| A `variant_leaf_rows_only/naming_status_queue_self_leafrows.patch` | resolved self symbol, only for rows that have a Leaf line (rows without one contribute callers only, as SUMMARY.md says) | 7762 | 2200 | 1158 | 201 | 2 (partial -> open, lines 1174 / 1176) |
| B `naming_status_queue_self.patch` | resolved self symbol for every landed row (measured self_symbols.tsv included) | 7539 | 2438 | 1283 | 61 | 234 (232 closed -> partial, the same 2 partial -> open) |

Transitions A: partial->closed 431, open->closed 25, open->partial 27, partial->open 2.
Transitions B: partial->closed 431, open->closed 24, no_binding->closed 10, open->partial 33, no_binding->open 130, closed->partial 232, partial->open 2.

- Both also read `??_E` as `??_G` on both sides of the comparison (norm(), as the tracker does everywhere else); without it the resolved
  self (`??_G...`) never equals a queue line written `??_E...`.
- Tracker totals do not move with either patch: rec.json (--dump-rec), OPEN.tsv, BATCHES.tsv, ONE_PDB.tsv, SHARED_PDB.tsv,
  FUNCLETS_DONE.tsv are byte-identical before / after; SUMMARY.md differs in the one "Queue lines" sentence only.
- F-DEF75-2's lines 671 / 5192 / 5213 / 7484 go partial -> closed under both.
- "None goes the other way" does not hold exactly:
  - lines 1174 / 1176 (both patches): the queue's correct_symbol is itself an incomplete prefix (`??0CSlotTable_00c3a310`); it matched
    only the raw Leaf text. The lines are stale stand-in lines; annotate.
  - B only: 232 lines read `closed` today from the callers alone because the row has no Leaf line; the measured self symbol of the row
    is another spelling. Every one of those addresses is already split_fixable (160) or split_unknown (72) in the tracker, so B's
    `partial` is the truthful reading. A keeps them closed. Coordinator's choice; A is the change RN75-2 asked for, B is A plus that.

Files: QUEUE_STATUS_before.tsv, QUEUE_STATUS_after.tsv (B), QUEUE_STATUS_before_after.tsv (B: every changed line, with the tracker status
and resolved self symbol of its address), variant_leaf_rows_only/{QUEUE_STATUS_after.tsv,QUEUE_STATUS_before_after.tsv} (A),
naming_status.py (B, whole file), variant_leaf_rows_only/naming_status.py (A), naming_status.py.orig (HEAD).
Not checked: each object's symbol behind a resolved self (the tracker's own self_symbols.tsv measurement is taken as is).
