# fix1: table lines the landed naming groups deleted while a landed row still binds the old spelling

**My defect, not Codex's.** `tools/census.py` (the residual-binder census that turns a `delete` into a `rewitness`) compiles candidate
rows; in the background queues it ran without the wine lane environment, every candidate compile failed and it reported "0 residual
binders" for g03, g04, g05, g10, g11, g13, g14 (g02's census ran with the environment; re-run here as well). The kit now sources the
environment in `run.sh`, `census.py` refuses to run without it and fails when candidates leave no object.

## What the re-run found (`CENSUS_RERUN.tsv`, `DETAILS.tsv`)
All 238 `delete` lines of g02, g03, g04, g05, g10, g11, g13, g14 were censused again on HEAD e59f160c9c: 1,213 candidate rows compiled
(every landed source that names the old identifier, or the target address and the identifier), 0 without an object.
**27 deleted lines over 24 addresses still have a landed binder**, i.e. the table lost a spelling that is still in the code.

## The fix (`TABLE_CHANGES.tsv`, apply_table format)
27 `add` lines: the old spelling back at its address, witnessed by a landed row that binds it (`DETAILS.tsv`: group, address, old spelling,
the binder used as witness, every binder found, tracker state before and after). apply_table --dry on HEAD: 27 add, misses 0,
**multi-target after: 20** (before 20).

## Tracker (`EXPECTED_MOVES.tsv`, `SPELLING_MOVES.tsv`)
The fix makes the tracker true again, so it moves **back**: 19 addresses leave an agree status for a split (they never agreed: the binders
in `DETAILS.tsv` still use the old spelling), and 5 already-split addresses regain a spelling. These are the expected moves of the fix.
The respelt rows of the groups are untouched and stay right; what remains open at each address is the listed binders (ordinary T1 binder
respells: no Codex unit covers them).

## Not affected
Grades, objcmp SAME, tests, pk_all, vftables and the link checks of those groups ran with the lane environment. The `rewitness` lines g02
shipped were real. Groups staged from now on census with the environment (g12 and later).
