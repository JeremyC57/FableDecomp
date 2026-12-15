# Naming census refresh at ec2e9c7464 (2026-12-15)

This is the full census with object truth, rerun on the shared HEAD ec2e9c7464. That is after the advisor-work kits r01–r16, t01–t11, n01–n08 and tools01, and before n09. It replaces `2026-12-14_full_census/NAMING_WORK.tsv` as the input for the naming plan. The method and column meanings are unchanged from `2026-12-14_full_census/README.md`.

## How it was run
- Tools: `2026-12-14_full_census/tools/final.sh`.
- The census worktree moved from 0669736397 to ec2e9c7464.
- `inv.py` marked 385 cached rows stale and recompiled them: 360 because an included file changed, 19 because their catalog entry changed, 6 because their oracle line changed. Every other row was read from the per-row cache, which is keyed by source sha1.
- The census override (`ovr.json`, 45 rows) was emptied, and those rows' cache lines were dropped. g11 and g12 put the pragmas, flags and funclet lines into the catalog (GOTCHAS 770), so those rows now grade as catalogued.

## What is landed (`LANDED_STATE.tsv`)

| grade | rows |
|---|---:|
| RELOCATION_MATCH | 46,112 |
| MATCH | 12,061 |
| LIBRARY_MATCH (lib_verify proof) | 350 |
| LIBRARY_UNPROVEN_LANE (import libs missing on this lane) | 101 |
| DIFFER | 1 (0x007E2A60, owner hold) |

Totals:
- **Truly landed: 58,523 of 58,625 catalog rows.** That is 58,173 MATCH or RELOCATION_MATCH, plus 350 proven library stubs.
- 0 rows have no object, and there were 0 exceptions.
- `UNREAD_ROWS.tsv`: the census cannot read relocation pairs for 3 rows (multi-block TUs) or for the DIFFER row.

## Naming work (`NAMING_WORK.tsv`, `TRACKER_DIFF.tsv`, `NEVER_RECORDED.tsv`)

| bucket | object truth, per record (`SUMMARY.json`) | object truth, per address (`NAMING_WORK.tsv`) | tracker on HEAD |
|---|---:|---:|---:|
| standin | 7,306 | 6,626 | 7,370 |
| split_unknown | 6,404 | 6,404 | 6,351 |
| split_fixable | 3,775 | 3,775 | 3,787 |
| split_pdb_multi | 48 | 48 | 39 |
| rtti_conflict | 75 | 75 | 75 |
| agree_pdb | 34,984 | 34,974 | 35,006 |
| agree_std | 5,603 | 5,137 | 5,595 |
| agree_unverified | 3,099 | 2,587 | 3,103 |
| agree_descriptive | 2,326 | 2,317 | 2,335 |
| rtti_identified | 1,556 | 1,556 | 1,553 |

How the columns differ:
- `SUMMARY.json` counts the tracker's records over the census root. `NAMING_WORK.tsv` keeps one status per address, which is where the 7,306 v 6,626 standin gap comes from (noted in the 2026-12-14 delta section).
- `TRACKER_DIFF.tsv` lists the 245 addresses where the tracker on HEAD and object truth disagree. The largest group is 64 standin → split_unknown: a landed object binds a second spelling that the table does not hold.
- `NEVER_RECORDED.tsv` has 107 (symbol, target) pairs that landed objects bind but `reloc_bindings.tsv` does not hold. 37 would apply cleanly; 70 are held because the symbol is already bound at another target.

Spelling classes over all records: pdb 39,065 · unverified 15,202 · placeholder 11,340 · compiler_std 9,426 · descriptive 2,347.
