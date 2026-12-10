# Codex pass 32 (2026-12-10, account A): every function genuine byte-matching C++ does not reproduce yet

Owner, 2026-12-10: "create a new hand off with the remaining non matching rows for codex . You need to include our updated headers,
naming, and any other important documents and readmes. you can release any lingering claims on the unmatched rows so we actually give
the full amount to codex".

## The rows (`rows.tsv`, `ISSUES.tsv`, `RESERVED.tsv`: 216 rows, 247,021 bytes)
Chosen by `tools/select32.py` (reads the repo only). Four sets; nothing else is left (full scan 2026-12-09,
`docs/journal/2026-12/2026-12-09_full_scan.md`):

| set | rows | source |
|---|---|---|
| UNMATCHED | 199 | `rebuild/manifest/functions.tsv` minus the landed catalog minus the 35 interior rows. The script asserts this equals `UNMATCHED_ROWS.tsv`. |
| FIX | 2 | the FIX campaign's leftovers (`pending/2026-12-10_fix_nonmatching/`): 0x00BDC510 (FIX5/6/7 + FAB2 escalations) and 0x00BF4570 (FIX8/9 escalations), at their true extents 1134 / 4880. The escalation folders were copied from the coordinator's scratch to `pending/2026-12-10_fix_nonmatching/escalations/`. |
| T1B | 11 | `pending/2026-12-06_alloc_factories/POOL_T1B.tsv` rows with no manifest line that did not land (held by T1B10..T1B14, `pending/2026-12-08_t1b*_held`). |
| BAKED | 4 | landed rows graded `baked_address` by `tools/landed_metrics.py` (0x0099A410, 0x00C16580, 0x00C22A00, 0x00CD3F40). |

`UNMATCHED_NOW.tsv` (334 rows) is stale: 139 of its rows have landed and 4 left the function list. It ships only for its notes.

## What was released (2026-12-10)
Every hold on these rows, so Codex gets the full set (COORDINATION_CLAIMS.tsv, the 12 lines dated 2026-12-10 above the pass 32 claim):
- account B's open row claims (B has stopped): 0x00F1EED0 (terminal), 0x00A7A0A0, 0x00C20720, 0x012139DB..F6, 0x012152D0 (blocked),
  0x0092F310 (parked) released; 0x007FA26C closed as moot (it left the function list; its real start 0x007FA230 is in this pass);
- account A: the FIX3..FIX8 + FAB1 claim done (25 of 27 landed, 2 released here); the Tier 1b claim done (11 held rows released here);
  the stale `engine/CSalSw*.h` header claim done; the stale Codex pass 28 reservation released;
- `UNMATCHED_ROWS.tsv`: all 199 statuses now read `reserved (Codex pass 32, 2026-12-10; ...; was: <old status>)`. 181 were account B's
  B12A / B12B reservations; the owner holds (object-grouping build mode), B's escalated / blocked / terminal notes and the parked rows
  keep their text in the `was:` chain;
- no lock in the lane's lock folder names any of the rows. The 7 rows a `T3_PORT_QUEUE.tsv` line mentions are not claims; they are
  flagged `T3_PORT` in ISSUES.tsv and Codex reports their ports in NAME_CONFLICTS.tsv.

New claim: `Codex pass 32 (216 rows: pending/2026-12-10_codex_pass32/rows.tsv)`, reserved. `RESERVED.tsv` makes
`reserved_check.py` hold any other landing of these rows until the pass is returned.

## Building the package (coordinator lane)
```
D=rebuild/candidates/manual/pending/2026-12-10_codex_pass32
python3 $D/tools/select32.py                                   # rows.tsv + ISSUES.tsv
python3 tools/decomp_pipeline/naming_status.py --dump-rec $S/p32/rec.json; git checkout -- rebuild   # the tracker record at HEAD
python3 $D/tools/name_answers.py $S/p32/rec.json $S/p32/NAME_ANSWERS.tsv --locks $S/w22/nflocks --rtti rebuild/manifest/rtti-vtables.tsv
EGOD_PDB=.../Ego_d.pdb EGOD_EXTRACT=$S/p32/egx REL_EXTRACT=$S/p32/rel EGOR_SYMBOLS=.../Ego_r.symbols.txt \
  FABLEWIN_SYMBOLS=.../FableWin.symbols.txt python3 $D/tools/prep_evidence.py
S=$S FABLE_EXE=... NAME_ANSWERS=$S/p32/NAME_ANSWERS.tsv EGOD_EXTRACT=$S/p32/egx REL_EXTRACT=$S/p32/rel PDBX=<dir with
  Ego_r / FableWin .modules.txt and .publics.txt> python3 $D/build.py      # -> $S/codex32/fabledecomp_codex_pass32_2026-12-10/
```
The package carries today's `rebuild/include` tree, the name tables (answers / pdb / state / hints), the docs and every lesson since
pass 24, and no retail bytes and no PDB.

## Files here
`README_CODEX.md` and `PROMPT_CODEX.md` (what Codex reads), `NAMING_FIRST_TIME.md` (updated for the one-PDB rule),
`NAMING_AND_HEADERS.md`, `NAMES_README.md`, `RULE7_AMENDMENT.md` (pass 31's, still in force), `build.py`, `tools/`.
