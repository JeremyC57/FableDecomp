# Naming census at d7a0bc1bca (2026-12-15; first run at ec2e9c7464, deltas at 3d3ab88ad4 and d7a0bc1bca)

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

## Delta at 3d3ab88ad4 (2026-12-15, after the PLAN3 kits through S2_SUBDEF)

The files in this folder are now the census at **3d3ab88ad4**, replacing the ec2e9c7464 files (that baseline is in git history at a4c8e036e2).

How it was run:
- Same tools: `final.sh` with the census worktree moved from b5290f8cb1.
- `inv.py` marked 690 cached rows stale and recompiled them: 660 because of an include, 24 catalog, 6 oracle. Two workers took 664 s.
- The override is still empty.

Grades are unchanged except RELOCATION_MATCH, 46,112 → 46,116. The truly landed count stays at 58,523 of 58,625 plus the 4 new rows, and the one DIFFER is still 0x007E2A60.

Changes by status since ec2e9c7464:

| status | ec2e9c7464 | 3d3ab88ad4 | change |
|---|---:|---:|---:|
| agree_pdb | 34,984 | 35,229 | +245 |
| agree_descriptive | 2,326 | 2,378 | +52 |
| agree_unverified | 3,099 | 3,154 | +55 |
| agree_std | 5,603 | 5,401 | −202 |
| split_fixable | 3,775 | 3,676 | −99 |
| split_unknown | 6,404 | 6,384 | −20 |
| rtti_identified | 1,556 | 1,481 | −75 |
| rtti_conflict | 75 | 116 | +41 |
| standin | 7,306 | 7,312 | +6 |

The counts are object truth per record (`SUMMARY.json`).

Moves per address in `NAMING_WORK.tsv`, by cause:

**Kit work:**
- split_fixable → agree_pdb: 111.
- rtti_identified → agree_pdb: 75.
- agree_std → agree_pdb: 28.
- rtti_conflict → agree_pdb: 21.
- Smaller moves: split_unknown → agree_std 7, agree_unverified → agree_pdb 4, split_unknown → agree_pdb 2, never recorded → agree_pdb 2, standin → agree_std 2, standin → agree_pdb 1, agree_descriptive → agree_pdb 1.

**Measurement change, not regressions:**
- tools01 (owner decision "change the tracker", EXTRA_RULES 2026-12-15) classes `??_7` vftables by class and RTTI type descriptor instead of as compiler names. That re-sorted about 185 vftable addresses at 0x0122xxxx–0x012Bxxxx that were agree_std:
  - agree_std → rtti_conflict: 60, plus standin → rtti_conflict 2. These are vftables whose landed class spelling differs from the RTTI descriptor, e.g. `??_7CAEnvironmentInteraction@@6B@` and `??_7CCombatAbilityStrafeDef_Retail@@6B@`.
  - agree_std → agree_unverified: 59.
  - agree_std → agree_descriptive: 53.
  - agree_std → standin: 11.
  - split_unknown → split_fixable: 11.
- The 62 new rtti_conflict vftables are a new work family. Fix them under the rtti_conflict rule: an Option S thin row or a shared-header subclass, never a row-local subclass.

Never-recorded addresses fall from 342 to 309. `NEVER_RECORDED.tsv` now holds 75 (symbol, target) pairs: 9 apply cleanly (1 status move) and 66 are held because the symbol is bound at another target.

The census's own table fixes are 3 rewitness lines with 0 status moves. Both sets ride into the next K kit.

`UNREAD_ROWS.tsv`: unchanged apart from row order (3 multi-block TUs plus the DIFFER row).

## Delta at d7a0bc1bca (2026-12-15 late evening, after the PLAN3 kits through S2_CF3)

The files in this folder are now the census at **d7a0bc1bca**.

How it was run:
- `final.sh`, with the census worktree moved from 3d3ab88ad4.
- `inv.py` marked 1,956 cached rows stale, all because an include changed (S2_SIZE2's and S2_K002's shared def headers have about 1,800 includers). They were recompiled in 1,044 s on two workers.

Grades are unchanged.

Changes since 3d3ab88ad4, as object truth per record:

| status | change |
|---|---:|
| agree_pdb | +33 |
| rtti_conflict | −12 |
| split_fixable | −12 |
| agree_unverified | −8 |

These come from V01's renames (twelve vftables, eight constructors, eight Alloc factories), S2_SUBDEF and S2_SNOW, and the other PLAN3 kits. Never-recorded addresses: 309 -> 308.

The census's table fixes went into kit K01c:
- 8 rewitness lines for V01's constructor selves;
- 5 retired descriptive names whose addresses now agree with a PDB self.
The 6 spelling-only adds that K01 and K01b held are held again.

The GetSubDef copy kits (S2_SELFIX*, S2_SIZE*, S2_TBD1, S2_CF*, S2_CFG1) move no tracker status by design: they change copies, not names.
