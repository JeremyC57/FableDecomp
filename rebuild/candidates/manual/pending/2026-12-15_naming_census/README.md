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

The files in this folder were the census at **d7a0bc1bca** until the next delta below.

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

## Delta at 0892fbdc83 (2026-12-15 night, after the PLAN3 kits through N1_TCP)

The files in this folder are now the census at **0892fbdc83**.

How it was run:
- `final.sh`, with the census worktree moved from d7a0bc1bca.
- `inv.py` marked 588 cached rows stale (578 by a changed include, 5 by catalog, 5 by oracle). They were recompiled on two workers.

Grades: MATCH +1 and RELOCATION_MATCH +3, the four new rows (N1_IDD 0x00A696B0 / 0x00A696C0, N1_TCP 0x0069EEB0 / 0x0069EEC0); selfs 56,811 -> 56,815.

Tracker changes since d7a0bc1bca:

| status | change |
|---|---:|
| agree_pdb | +52 |
| split_fixable | −28 |
| agree_unverified | −10 |
| split_pdb_multi | −6 |
| standin | −3 |
| split_unknown | −1 |

**The night's kits add up exactly.** The EXPECTED_MOVES of the 20 kits landed between d7a0bc1bca and 0892fbdc83 (S2_SPLIT26, K01c, S2_SPLIT26S, N1_INV1, S2_SPLIT26E, N1_IDA, N1_IDB, S2_SPLIT26M, N1_IDC, S2_SPLIT26D, S2_SPLIT26H, N1_IDD, S2_FC2S, S2_FC1, S2_FC1S, S2_FC5, S2_FC6, S2_FC7, N1_TCP0, N1_TCP) sum to 53 moves with the same net change per status, plus the four new rows. The family (c) copy kits move no status by design.

Spelling classes: pdb +12, placeholder −15, unverified −39. Never-recorded addresses: 75 lines (unchanged).

The census's table fixes (`fix4`): one rewitness, `?IsMapLoading@CWorldMap@@QBE_NJ@Z` at 0x004FD000, whose witness is the self (0x004FD000) rather than a binder; 0x0088E2A0 binds it (N1_IDC). It is handed to N1's next kit. 0 status moves.

## Delta at 2f36a89b52 (2026-12-16 early morning, after the PLAN3 kits through S2_STY)

The files in this folder are now the census at **2f36a89b52**.

How it was run:
- `final.sh`, with the census worktree moved from 0892fbdc83.
- `inv.py` marked 2,893 cached rows stale, all because an include changed (132 changed files, 3,071 with includers). They were recompiled on two workers in 1,318 s.

Grades: unchanged (no new rows). Selfs 56,815.

Tracker changes since 0892fbdc83:

| status | change |
|---|---:|
| agree_pdb | +108 |
| rtti_identified | −92 |
| split_fixable | −16 |
| split_unknown | −1 |
| agree_unverified | +1 |

**The kits add up exactly.** The 18 kits landed between 0892fbdc83 and 2f36a89b52 (S2_FC9, S2_FC2, S2_FC2T, S2_FC3, S2_FC3S, S2_E2T, S2_E2U, S2_E2V, S2_PMC, S2_STX, S2_FC4, S2_FC4S, S2_FC8, S2_FC8S, S2_MBC, S2_E2W, S2_E2X, S2_STY) have 109 EXPECTED_MOVES lines with the same net change per status. The family (c) copy kits (FC*, MBC) move no status, as designed.

Spelling classes: pdb +92, placeholder −7, unverified −110. Never-recorded addresses: 308 (unchanged).

`TRACKER_DIFF.tsv` gains one line. At 0x00B90270 the objects read agree_pdb, but the tracker reads split_fixable, because of the `??0CEnginePrimitiveManagerOcclusionBase@@QAE@PAX@Z` spelling bound at 0x00BEBC30. This is the known PAX delete, handed to N2.

The census's table fixes (`fix4`) are unchanged: the one rewitness of `?IsMapLoading@CWorldMap@@QBE_NJ@Z` at 0x004FD000 onto 0x0088E2A0, still with N1. 0 status moves.

## Delta at 110a0fe10b (2026-12-16 morning, after the kits through S2_12)

The files in this folder are now the census at **110a0fe10b**.

How it was run:
- `final.sh`, with the census worktree moved from 2f36a89b52.
- `inv.py` marked 4,288 cached rows stale (4,282 by a changed include, 4 by catalog, 2 by oracle; 38 changed files, 4,516 with includers). Two workers recompiled them in about 1,990 s.

Grades: unchanged (58,633 rows; no new rows). Selfs 56,815.

Tracker changes since 2f36a89b52:

| status | change |
|---|---:|
| agree_pdb | +25 |
| split_fixable | −13 |
| rtti_identified | −5 |
| standin | −4 |
| agree_unverified | −2 |
| rtti_conflict | −1 |

**The kits add up exactly.** The 10 kits landed between 2f36a89b52 and 110a0fe10b (S2_PAX, S2_E2Y, S2_CPL, S2_PGC2, S2_CVR, N1_DIS, S2_08, S2_P2D, N1_DISF, S2_12) have 25 EXPECTED_MOVES lines with the same net change per status. N1_DISF moves no status by design.

Spelling classes: pdb +12, placeholder −8, unverified −18. Never-recorded addresses: 310 (+2).

`TRACKER_DIFF.tsv`:
- loses 0x00B90270 (S2_PAX closed it);
- gains one line at the vftable 0x0129A758: the objects now read split_fixable and the tracker still reads rtti_conflict. Since N1_DIS the unit rows 0x00995DC0 / 0x00995DF0 / 0x00997240 bind the RTTI `??_7CCompressedMemoryDataInputStream@@6B@`, and 0x00996990 still binds the `_Retail` placeholder. N1_DIS booked this as the 0x00996990 port, which waits on nf293.

The census's table fixes (`fix4`): none. The IsMapLoading rewitness went in with N1_DIS.

Caveat withdrawn (FINDINGS 2026-12-16, N4 correction): an earlier note here said the census pairs miss calls into a COMDAT the row's own object defines. That came from a probe that read the wrong compiler flags; rebuilt with their catalog flags the 16 rows call retail's target, and drv.py does not follow calls. The pairs stand.

## Delta at be1e7e2ca5 (2026-12-16 morning, after the kits through S1_SIG3)

The files in this folder are now the census at **be1e7e2ca5**.

How it was run:
- `final.sh`, with the census worktree moved from 110a0fe10b.
- `inv.py` marked 206 cached rows stale (194 by catalog, 12 by a changed include; 511 changed files, 523 with includers). Two workers recompiled them in about 110 s.

**Grades: two landed rows regressed.** RELOCATION_MATCH −2, DIFFER +2. The rows are 0x0090010E (`??1CAIStateGroup_WanderAroundShops@@UAE@XZ`) and 0x00900533 (`??1CAIStateGroup_BalverineCornered@@UAE@XZ`), now DIFFER(52v27) with LEAF_NOT_GRADED: no object defines their `??1`. Selfs 56,813 (−2). The cause:
- Both rows are Option S thin rows that include the sources of 0x009000F2 and 0x00900517, the deleting destructors whose old stand-in TUs emitted these implicit destructors.
- N1_E1C (b7a294abd6) renamed those two files (`scalardeletingdestructor` became `ScalarDeletingDestructor`) and made them thin rows of the ctor units 0x009000BC and 0x009004E0.
- The two dependents still name the old lowercase files. The wine lane resolves them case-insensitively, so they now compile the ctor units, which reference the `??1` but do not define it.
- These are the only two grade changes in 58,633 rows, and the only two `#include` targets that are missing in exact case.
- The fix is N1's kit N1_E1FIX. The gate patch N4_TOOLS2 will stop a kit that renames or replaces a source a landed non-owner includes, and step 1 will reject includes that are missing in exact case.

Tracker changes since 110a0fe10b:

| status | change |
|---|---:|
| agree_pdb | +306 |
| rtti_identified | −217 |
| split_fixable | −88 |
| split_unknown | −6 |
| agree_descriptive | +5 |
| agree_std | +3 |
| standin | −2 |
| split_pdb_multi | −1 |

**The tracker moves add up exactly, but the tracker cannot see the regression.** The 13 kits landed between 110a0fe10b and be1e7e2ca5 have 315 EXPECTED_MOVES lines with the same net change per status: S2_LV1, N1_K6P, S1_01, S2_SIG1, S1_SIG1, S2_SIG2, N1_E1A, S1_ALI1, S1_SIG2, N1_E1B, N1_E1C, N4_ASM1 and S1_SIG3. The tracker reads the tables, and the two broken rows' self_symbols lines still say RELOCATION_MATCH. So the E1 result is 189 clean thin rows, plus 2 (0x009000F2 and 0x00900517) whose conversion broke a dependent. Until N1_E1FIX lands, the true landed count is two below the tables.

In the objects, all 191 E1 rows read agree_pdb, the same as in the tracker.

**Update (N1_E1FIX, 511d3d241f):** the two dependents are repaired. 0x00900533 is now a thin row of the BalverineCornered ctor unit 0x009004E0, which moved onto its shared header and emits the `??1` EQ. 0x0090010E is a thin row of 0x009000F2's restored pre-E1C unit. The ported WanderAroundShops unit would emit a /Os `??_G?$CIntelligentPointer<CThing>` copy that differs from retail 0x004A9710 only by optimisation mode (T3 n1_e1fix 0x009000F2). So the E1 result is **190 thin rows**; 0x009000F2 reads split_fixable.

Spelling classes: pdb +217, unverified −384, placeholder −11, compiler_std −1. Never-recorded addresses: 311 (+1).

`TRACKER_DIFF.tsv` (244 lines, unchanged):
- loses 0x00430470 (S1_SIG3 closed it);
- gains 0x0041DB84, where the tracker reads split_fixable and the objects read agree_pdb. The tables still witness the `long` ShowErrorMessage spelling (`QAEXJ@Z`) at 0x0041CFB2. T3 nf300 and plan3_S1_01 track it; strike them once a table line follows the objects.

The census's table fixes (`fix4`), applied in this commit: two rewitness lines. `??1CAIStateGroup_GoToPub@@UAE@XZ` at 0x008FDCCA moves to witness 0x009001D6, and `??1CHeroCombatDef@@UAE@XZ` at 0x00458B9D moves to 0x00458B81. In both, the old witness became an E1 thin row that no longer binds the symbol. Multi-target 44 → 44.

## Delta at 11ea29ee38 (2026-12-16, after N4_FIX1, S1_ECS, N1_RS and N1_E1FIX)

The files in this folder are now the census at **11ea29ee38**.

How it was run: `final.sh`, with the census worktree moved from be1e7e2ca5. `inv.py` marked 3,878 cached rows stale (3,876 by a changed include, 2 by catalog; 23 changed files, 4,050 with includers).

**Grades:** DIFFER −2, RELOCATION_MATCH +2. The only grade changes are 0x0090010E and 0x00900533, which go from DIFFER(52v27) back to RELOCATION_MATCH: N1_E1FIX repaired them. Selfs 56,815 (+2). No other row changed grade, so the four kits landed before the includer gate broke nothing.

Tracker changes since be1e7e2ca5: agree_pdb +1, split_fixable −1. **The kits add up exactly.** Their 3 EXPECTED_MOVES lines have the same net change:
- N4_FIX1: 0x006C1DD0 split_fixable → agree_pdb;
- S1_ECS: 0x00784260 split_fixable → agree_pdb;
- N1_E1FIX: 0x009000F2 agree_pdb → split_fixable.

N1_RS moves nothing by design.

`TRACKER_DIFF.tsv` gains one line, at 0x009000F2: the tracker reads split_fixable and the objects read rtti_identified. N1_E1FIX restored the stand-in self `?CAIStateGroup_WanderAroundShops_ScalarDeletingDestructor@@YIPAXPAXHI@Z`, while N1_E1C's `??_G` table line, witnessed by 0x009000BC, stays true. T3 n1_e1fix 0x009000F2 covers it.

The census's table fixes (`fix4`), applied in this commit: two rewitness lines. `??1CAIStateGroup_WanderAroundShops@@UAE@XZ` at 0x0090010E moves to witness 0x009000F2, and `??1CAIStateGroup_BalverineCornered@@UAE@XZ` at 0x00900533 moves to 0x00900517. The thin rows now define those destructors through their parents' objects rather than binding them, and the parents' `??_G` are the binders. Multi-target 44 → 44.

## Delta at 620c90ea47 (2026-12-16, after the eight kits N1_MZB through N1_E1P0, with N4_TOOLS2 and N4_TOOLS3 patch 01 applied)

The files in this folder are now the census at **620c90ea47**.

How it was run: `final.sh`, with the census worktree moved from 11ea29ee38. `inv.py` marked 268 cached rows stale (258 by a changed include, 9 by oracle, 1 by catalog; 53 changed files, 339 with includers).

**Grades: unchanged** (58,633 rows). Selfs 56,815.

Tracker changes since 11ea29ee38:

| status | change |
|---|---:|
| agree_pdb | +45 |
| split_fixable | −29 |
| rtti_identified | −12 |
| split_unknown | −4 |

**The kits add up exactly.** The eight kits landed in this interval have 47 EXPECTED_MOVES lines with the same net change per status:

| kit | moves |
|---|---:|
| N1_MZB | 1 |
| S1_SIG4 | 21 |
| N1_E1M | 9 |
| S1_SIG5 | 3 |
| S1_CSM1 | 1 |
| N1_E1SP | 2 |
| S1_ALC1 | 10 |
| N1_E1P0 | 0 |

N1_MZB and S1_CSM1 passed step 6b only on hand definer checks; this census is their independent check. Never-recorded addresses: 313 (+2).

`TRACKER_DIFF.tsv` gains 5 lines (250):
- **Two stale table lines and one stale copy.** In each, the tracker reads split_fixable and the objects agree_pdb:
  - 0x00413590, `?Reset@CCodeSectionManagerPointer@@QAEXPAVCCodeSectionManager@@@Z`, witness 0x004B3A20;
  - 0x013CAA68, `?g_pCodeSectionManager@@3UCCodeSectionManagerPointer@@A`, witness 0x004B3A20.
  
  The objects show 0x004B3A20 binding the PDB `CCountedPointer` / `CTBaseSingleton` spellings since S1_CSM1. These two lines go to the S1 sweep for a table-delete kit after one object check.
  - 0x006E3B10, `?PlaySpeech@CTCTalk@@QAEJKW4EDialogueLayer@@_N1@Z`, witness 0x01229DE0. **This line is not stale; the copy is.** 0x01229DE0's source is 0x007E5FF0's TU copied verbatim, not included. S1_SIG4 changed 0x007E5FF0, so the copy still references the old spelling. The census reads only 0x01229DE0's graded thunk, which is why it called the line stale. The S1 kit brings the copied text up to its owner's, proves the thunk unchanged, and only then deletes the line. N4 is listing every copied-TU row that has drifted from its owner.
- **Two static-initializer selves.** 0x01224230 `_$E1` and 0x0122A960 `_$E2`: the object status moved from standin to agree_std since 11ea29ee38 with the spelling unchanged, while the tracker still reads standin. The cause is not yet traced; it is recorded only.

The census's table fixes (`fix4`): none.

## Delta at f2ece792a5 (2026-12-16, after the six kits S1_LV3 through N1_B1)

The files in this folder are now the census at **f2ece792a5**.

How it was run: `final.sh`, with the census worktree moved from 620c90ea47. `inv.py` marked 216 cached rows stale (209 by a changed include, 6 by oracle, 1 by catalog; 25 changed files, 241 with includers).

**Grades: unchanged** (58,633 rows: MATCH 12,062, RELOCATION_MATCH 46,119, LIBRARY 451, DIFFER 1).

Tracker changes since 620c90ea47:

| status | change |
|---|---:|
| agree_pdb | +21 |
| split_fixable | −10 |
| rtti_identified | −8 |
| split_unknown | −6 |
| agree_unverified | +3 |
| agree_std | +2 |
| standin | −2 |

**The kits add up exactly.** The six kits landed in this interval have 28 EXPECTED_MOVES lines with the same net change per status:

| kit | moves |
|---|---:|
| S1_LV3 | 3 |
| S1_NST1 | 11 |
| N1_E1EN | 6 |
| S1_TBL1 | 5 |
| S1_QM1 | 0 |
| N1_B1 | 3 |

N1_E1EN and N1_B1 passed step 6b with hand definer checks (`orphan_check.py --symbols`); this census is their independent check.

Never-recorded addresses: 315 (+2). Both are new E1 thin-row selves defined only by their parent units: `??1CEnginePrimitiveManagerText@@UAE@XZ` at 0x00BC7B20 (N1_E1EN, parent 0x00BC6B50 unit) and `??1CGamePlayerInterface@@UAE@XZ` at 0x00446BE0 (N1_B1, unit 0x00449420). Same shape as earlier thin rows.

`TRACKER_DIFF.tsv` loses 5 lines (245), all explained by S1_TBL1:
- the two stale table lines 0x00413590 and 0x013CAA68 (witness 0x004B3A20) are deleted;
- 0x006E3B10 PlaySpeech: 0x01229DE0's copy of its owner TU now carries S1_SIG4's spelling, so the line is consistent;
- **`_$E1` 0x01224230 / `_$E2` 0x0122A960 (traced):** they are 0x013CAA68's static initializer and atexit pair. Their object status moved standin → agree_std when the stale `g_pCodeSectionManager` line went, so tracker and objects now agree.

**rtti_conflict is 28 above the first census (75 → 103, traced).** 50 addresses entered it and 22 left:
- **Entered (50):** all are `??_7` vftable symbols, and 49 of them have the same spelling as at the first census. They moved because of tools02 (6908de24e9), which applied the owner's ruling to class vftable names by their class. Under it, a vftable whose spelling disagrees with its RTTI class is now rtti_conflict, where it used to be agree_std or standin. Examples are `??_7CQuestInfoElementBar@@6B@`, which drops RTTI's NPlayerGui scope, and the `CPersistContext_TransferableVector` vftables. This is newly visible naming work, not a regression.
- **Left (22):** all 22 now read agree_pdb, fixed by landed kits.

The census's table fixes (`fix4`): none.

## Delta at 75b14452da (2026-12-16, after the first eight PLAN4 landings, N1_FWD1 through P4A_VFT1)

The files in this folder are now the census at **75b14452da**.

How it was run: `final.sh`, census worktree moved from f2ece792a5. `inv.py` marked 632 cached rows stale (548 by a changed include, 76 by oracle, 8 by catalog; 97 changed files, 657 with includers).

**Grades: unchanged** (58,633 rows: MATCH 12,062, RELOCATION_MATCH 46,119, LIBRARY 451, DIFFER 1).

Tracker changes since f2ece792a5 (the object column moves the same way, except split_fixable −81 against the tracker's −80):

| status | change |
|---|---:|
| agree_std | +128 |
| agree_pdb | +102 |
| split_fixable | −80 |
| standin | −66 |
| split_unknown | −65 |
| rtti_identified | −12 |
| rtti_conflict | −6 |
| agree_unverified | −1 |

**The kits add up exactly.** The eight kits landed in this interval have 230 EXPECTED_MOVES lines with the same net change per status:

| kit | moves |
|---|---:|
| N1_FWD1 | 6 |
| P4A_E1R1 | 9 |
| N4_FIX2 | 0 |
| P4B_EP0 | 15 |
| P4A_E1R2 | 7 |
| S1_QM2 | 3 |
| P4B_EP1 | 177 |
| P4A_VFT1 | 13 |

- **The initializer-pair route holds in the objects as well.** The 64 thunk rows of P4B_EP0 and P4B_EP1 read agree_std on both columns. Their closing depends on the `datum_witnesses.tsv` lines that gate step 4w added.
- N1_FWD1, P4A_E1R1, P4A_E1R2, P4B_EP0, P4B_EP1 and P4A_VFT1 were the first kits to pass with N4_TOOLS3b's definer census in step 6b. This census is their independent check.

Never-recorded addresses: 320 (+5). Each is a self that a landed kit made a thin row's or a forwarder's, with no table witness of its own:
- the destructor selves of P4A_E1R2's units: 0x00A996D0, 0x006ED480, 0x00B94B50, 0x00A6B5B0;
- N1_FWD1's 0x00657470 and 0x00749BF0;
- 0x009EA540 moves from `removed_earlier` to recorded through N1_FWD1's new table line.

`TRACKER_DIFF.tsv` stays at 245 lines. The only change: 0x009EA540 (agree_unverified v split_fixable) goes, settled by N1_FWD1's ruling R8.

**Table fixes (`fix4`): 2 rewitness lines, 0 status moves, applied in this commit.**
- `??0CQuestInfoElement@NPlayerGui@@QAE@M@Z` at 0x00656795 is now witnessed by 0x00656C3C. P4A_VFT1 changed the old witness 0x00656BA2.
- `?Invoke@AutoTinyThunkTarget@@QAEXXZ` at 0x0099EAE0 is now witnessed by 0x012289F0. P4B_EP1 made the old witness 0x01228EA0 a thin row.

## Delta at 40f2a809a0 (2026-12-16, after seven more PLAN4 landings, P4A_E1N1 through P4A_E3C, with P4B_TOOLS_AL and P4B_TOOLS_PROC applied)

The files in this folder are now the census at **40f2a809a0**.

How it was run: `final.sh`, census worktree moved from 75b14452da. `inv.py` marked 50 cached rows stale (37 by oracle, 12 by a changed include, 1 by catalog; 100 changed files, 112 with includers).

**Grades: unchanged** (58,633 rows: MATCH 12,062, RELOCATION_MATCH 46,119, LIBRARY 451, DIFFER 1).

Tracker changes since 75b14452da:

| status | change |
|---|---:|
| agree_pdb | +79 |
| agree_std | +60 |
| rtti_identified | −44 |
| split_unknown | −34 |
| split_fixable | −33 |
| standin | −28 |

**The kits add up exactly.** The seven kits landed in this interval have 139 EXPECTED_MOVES lines with the same net change per status:

| kit | moves |
|---|---:|
| P4A_E1N1 | 5 |
| P4B_EP3 | 63 |
| P4B_EP5 | 14 |
| P4A_E3A | 14 |
| P4A_E3B | 19 |
| P4B_EP6 | 14 |
| P4A_E3C | 10 |

P4B_TOOLS_AL (step 7d alignment, R1c) and P4B_TOOLS_PROC (agree_proc, step 4p, R10) are applied. TOOLS_PROC alone moves no record, as its dump diff said: agree_proc has 0 records until the 17-pair kit lands. Never-recorded addresses: 320 (unchanged). The census's table fixes (`fix4`): none.

`TRACKER_DIFF.tsv` grows by 4 lines, to 249: 5 added, 1 removed.
- **Added:** five `_$E1` initializers. Each reads agree_std in the objects and standin in the tracker:
  - 0x0121EA20, 0x0121EBA0 and 0x0121EBC0 (P4B_EP5's initializer owners);
  - 0x01223FC0 and 0x01224C50 (P4B_EP6's).
  - The objects bind the datums' PDB spellings. In the tracker, each datum's table witness is another row, and step 4w adds witness lines for Option S thin rows only, so these initializers stay standin.
  - Agent B reported the EP6 pair in its kit README. The gap is the 4w scope, not a wrong name, and it is left to a later witness rule.
- **Removed:** 0x0122AE7E, which P4B_EP6 closed under R1c.

## Delta at f8a416642e (2026-12-16, after seven more PLAN4 landings, P4A_E3D through P4A_C7A, with the DN1 note pass and its correction)

The files in this folder are now the census at **f8a416642e**.

How it was run: `final.sh`, census worktree moved from 40f2a809a0. `inv.py` marked 80 cached rows stale (19 by oracle, 61 by a changed include; 104 changed files, 175 with includers). fix4 had no table change to make.

**Grades: unchanged** (58,633 rows: MATCH 12,062, RELOCATION_MATCH 46,119, LIBRARY 451, DIFFER 1).

Tracker changes since 40f2a809a0:

| status | change |
|---|---:|
| agree_std | +65 |
| agree_pdb | +46 |
| agree_proc | +17 |
| agree_descriptive | +1 |
| agree_unverified | −1 |
| split_fixable | −6 |
| standin | −18 |
| rtti_identified | −31 |
| split_unknown | −73 |

**The kits add up exactly.** The seven kits landed in this interval have 129 EXPECTED_MOVES lines with the same net change per status:

| kit | moves |
|---|---:|
| P4A_E3D | 16 |
| P4A_E3E | 11 |
| P4B_EP7 | 51 (17 agree_proc, ruling R10b) |
| P4A_MIX1 | 8 |
| P4B_STL1 | 28 |
| P4B_EP8 | 5 |
| P4A_C7A | 10 (1 agree_descriptive: the R11 tier-B-alone row 0x009FD8D0) |

The DN1 note pass (83c0917605, corrected by 41897b5eba under ruling R6b) changes the note column of `descriptive_names.tsv` only and moves no record. Never-recorded addresses: 320 (unchanged).

`TRACKER_DIFF.tsv` shrinks by 1 line, to 248: 1 added, 2 removed.
- **Added:** 0x0121E480, P4B_EP8's AttitudeStrings initializer. It reads agree_std in the objects and standin in the tracker. The datum's table witness is the binder 0x00683C10, so this initializer has no witness line. It is the same step 4w scope gap as the five `_$E1` initializers of the 40f2a809a0 delta, and agent B reported it in the kit README.
- **Removed:** 0x0042951B and 0x0042955B, the `_Rb_global<bool>` `_Rotate_left` / `_Rotate_right` copies, which now agree after P4B_STL1.

## Delta at d08e568148 (2026-12-16, after eight more PLAN4 landings, P4B_EP9 through P4B_STL4)

The files in this folder are now the census at **d08e568148**.

How it was run: `final.sh`, census worktree moved from f8a416642e. `inv.py` marked 2,263 cached rows stale (2,260 by a changed include, 3 by oracle; 148 changed files, 2,435 with includers): the STL3 / STL4 ports and C7H / F1C header opt-ins reach many includers. A container restart killed the first run in aggregation, after both shards had finished; the re-run at the same HEAD reused the shard cache, and the exact match below is its check.

**Grades: unchanged** (58,633 rows: MATCH 12,062, RELOCATION_MATCH 46,119, LIBRARY 451, DIFFER 1).

Tracker changes since f8a416642e:

| status | change |
|---|---:|
| agree_pdb | +71 |
| agree_std | +36 |
| agree_descriptive | +1 |
| rtti_identified | −1 |
| split_fixable | −1 |
| standin | −2 |
| split_unknown | −43 |
| agree_unverified | −61 |

**The kits add up exactly.** The eight kits landed in this interval have 112 EXPECTED_MOVES lines with the same net change per status:

| kit | moves |
|---|---:|
| P4B_EP9 | 5 |
| P4A_F1A | 30 |
| P4A_HOME1 | 1 |
| P4A_F1B | 23 (1 agree_descriptive: 0x00A10720, wchar mangling) |
| P4B_STL3 | 19 |
| P4A_C7H | 6 |
| P4A_F1C | 10 (9 closes, 0x006AF700 lateral split_unknown → split_fixable) |
| P4B_STL4 | 18 (17 closes, 0x009B7BC0 lateral) |

**fix4: 4 rewitness lines applied, 0 status moves.** The table witnesses of four STL tree symbols pointed at rows STL3 / STL4 changed; each now names a current binder (0x0042AEB5 → 0x0042C058, 0x008840D0 → 0x008843F0, 0x00884120 → 0x00884490, 0x009AA900 → 0x009AAEB0). Multi-target 44 → 44. Never-recorded addresses: 320 (unchanged).

`TRACKER_DIFF.tsv` shrinks by 1 line, to 247 (counted as the earlier deltas count it): 0x0121E480 (the AttitudeStrings initializer of the f8a416642e delta) is removed, closed by P4B_EP9's rewitness.

## Delta at 3ceb0f613b (2026-12-17, after five more PLAN4 landings, P4A_R11B1 through P4A_R11B4H)

The files in this folder are now the census at **3ceb0f613b**.

How it was run: `final.sh`, census worktree moved from d08e568148. `inv.py` marked 90 cached rows stale (61 by a changed include, 19 by oracle, 10 by catalog; 93 changed files, 154 with includers). The first run graded P4B_STL2's 0x0045BCE4 SRC_FAIL; the gate's verifier (recheck.py + vland.py) grades the same source RELOCATION_MATCH, so the census cache entry was set aside and the census re-run, which graded it RELOCATION_MATCH. A one-off census compile failure, not a source fault.

**Grades: unchanged** (58,633 rows: MATCH 12,062, RELOCATION_MATCH 46,119, LIBRARY 451, DIFFER 1).

Tracker changes since d08e568148:

| status | change |
|---|---:|
| agree_pdb | +72 |
| agree_std | +12 |
| agree_descriptive | −1 |
| split_fixable | −11 |
| split_unknown | −12 |
| agree_unverified | −60 |

**The kits add up exactly.** The five kits landed in this interval have 84 EXPECTED_MOVES lines with the same net change per status:

| kit | moves |
|---|---:|
| P4A_R11B1 | 31 (R11b base-anchored, letters only) |
| P4A_R11B3 | 18 (R11c sibling / derived, R11d TPI anchors; plus the CDrawAbilityButtonsPC swap, 0 moves) |
| P4B_STL2 | 12 (C6 vector `_M_clear`, two-callee binder) |
| P4A_R11B4 | 9 (CTCBase slot-2 OnRemove, plus 5 name corrections) |
| P4A_R11B4H | 14 (the last 7 OnRemove forwarders; family 17 / 17) |

fix4: no table change. Never-recorded addresses: 320 (unchanged). `TRACKER_DIFF.tsv`: 247 lines, unchanged.

## Delta at ef39827c7d (2026-12-17, a from-scratch census in a new container, after P4B_R7FIX2)

The files in this folder are now the census at **ef39827c7d**. Only P4B_R7FIX2 (20945c24eb) landed rows since d1ba59b072.

How it was run: `final.sh` (plan4 lane snapshot, S fixed to the new scratchpad, `ovr.json` = `{}` as since d7a0bc1bca, 4 workers) on a fresh worktree with an empty cache, so every one of the 58,633 catalog rows was compiled again (4,190 s). The VS 2003 toolset view was rebuilt first (`fetch_sdks.py vs2003-include`, 155 files SHA-1 checked) so the 9 `rtm-vs2003` rows grade on their own toolset.

**Grades: unchanged, row by row** (58,633 rows: MATCH 12,062, RELOCATION_MATCH 46,119, LIBRARY_MATCH 350, LIBRARY_UNPROVEN_LANE 101, DIFFER 1 = 0x007E2A60 on owner hold). This is the check that the rebuilt lane reproduces the old one.

Self symbols: 24 rows differ from d1ba59b072, all explained. 13 are P4B_R7FIX2's respelt rows; 11 differ only in an anonymous-namespace hash (`?A0x........`), which VC7.1 derives from the compile path, and the census worktree path changed.

**Tracker:** the net change since d1ba59b072 is exactly P4B_R7FIX2's 10 EXPECTED_MOVES (split_unknown -9, agree_std +9, split_fixable -1, agree_pdb +1), and each move is present. Object truth moves the same way. Never-recorded addresses: 321 (unchanged).

**fix4:** 3 rewitness lines applied (`_M_lower_bound` / `_M_upper_bound` bindings whose witness P4B_R7FIX2 respelt now witness at 0x005D8676), 0 status moves, multi-target 44 -> 44.

**Notes column:** the old scratch log behind the `vland --recheck-landed:` notes (`census/vl/grade.log`) did not survive, so its 51 rows were regraded with `recheck.py` + `vland.py --recheck-landed`. All 51 pass: 47 notes change because the old regrade predates the catalog fixes of g11 / g12 (42 EH funclet rows it graded whole now read RELOCATION_MATCH PASS; 5 pragma-sweep rows and 0x0065A5BB no longer need their sweep). About 100 library-proof notes differ only in the scratch path they print.

`hist_removed.tsv` (the removed-earlier / never-in-table split in NEVER_RECORDED.tsv) was rebuilt from this clone's history, which is shallow (1,085 commits); the split may differ for lines removed before that.

## Delta at d1ba59b072 (2026-12-17, after P4A_R11B2, P4B_R7FIX and P4A_R11B5)

The files in this folder are now the census at **d1ba59b072**.

How it was run: `final.sh`, census worktree moved from 3ceb0f613b. `inv.py` marked 13,385 cached rows stale, all by a changed include: P4B_R7FIX edited `stlport/fable_map.h`, so every includer was re-graded (90 changed files, 14,291 with includers).

**Grades: unchanged** (58,633 rows: MATCH 12,062, RELOCATION_MATCH 46,119, LIBRARY 451, DIFFER 1). The full re-grade of `fable_map.h`'s includers confirms that the R7FIX header fix (the `_M_lower_bound` / `_M_upper_bound` return spelled `_Link_type`, as STLport 4.6.2 declares it) changes no code bytes.

Tracker changes since 3ceb0f613b: agree_pdb +36, split_unknown −1, agree_unverified −35.

**The kits add up exactly** (37 EXPECTED_MOVES lines, same net change per status):

| kit | moves |
|---|---:|
| P4A_R11B2 | 18 |
| P4B_R7FIX | 0 (pure rename: 99 owners, 37 table lines renamed) |
| P4A_R11B5 | 19 |

**fix4: 29 rewitness lines applied, 0 status moves.** They move the witnesses of the bound symbols R7FIX renamed, and of their tree neighbours, onto current binders. Multi-target 44 → 44.

**Never-recorded addresses: 321 (+1).** 0x0072E4C0 `?CatchMessage@CTCMeshAutomaticEntityCreator@@QAEXABUCMessageOnMeshReplaced@@@Z`: under P4A_R11B2, binder 0x0072E560 calls that row's self spelling, and the symbol has no reloc_bindings line yet. The census simulates the add; no status moves. `TRACKER_DIFF.tsv`: 247 lines, unchanged.

## Refresh at ee6c74d765 (2026-12-20, link-first resume)
Census caught up after the new-container restart (refresh17 at 5eb979f7b7, 18,747 stale rows; refresh18 regraded the one SRC_FAIL row
0x00401670 to MATCH, a Wine start-up timeout), then refresh19 at ee6c74d765 (4,372 stale rows). Grades: RELOCATION_MATCH 46,255, MATCH 12,187,
LIBRARY_MATCH 351, LIBRARY_UNPROVEN_LANE 105, DIFFER 1 (0x007E2A60, unchanged), EXC 42 (hand-landed library stubs with no oracle row: a census
tool gap, not a code fault). No SRC_FAIL.
Tracker delta a1bfaed539 -> ee6c74d765: 114 moves. The 32 link-first kits landed in that range predicted 115 moves; the only difference is
0x004E89C5, moved by two kits in turn (CX1_GFSER_1 split_unknown -> split_fixable, CX1_GFSER_2 split_fixable -> agree_pdb), so the net move
agrees. fix4: 57 rewitness lines applied with this commit (predicted moves: 0x0121A3B0 and 0x0121ED70 `_$E1` agree_std -> standin).

## Refresh at db00df9013 (2026-12-20, after about 50 link-first kits)
480 changed files, so 19,629 rows were stale (19,480 through header includes). Refresh20 recompiled them in 1h45 on 2 workers. Grades: RELOCATION_MATCH
46,267 (+12), MATCH 12,187, LIBRARY_MATCH 351, LIBRARY_UNPROVEN_LANE 105, DIFFER 1 (0x007E2A60, unchanged), EXC 42 (the same census tool gap).
No SRC_FAIL.
Tracker ee6c74d765 -> db00df9013: agree_pdb +105, agree_descriptive +94, agree_unverified +7, standin -107, split_fixable -38,
split_unknown -36, agree_std -1. fix4: 24 rewitness lines applied with this commit, 0 status moves, multi-target 42 -> 42.
Not yet in the tracker: the contested mark for 0x00C2CD90 / 0x00C2DDE0, which still count as agree_pdb (coordinator follow-up), and the
8 remaining wrong ??_GCEventBase@@ selves, which still read agree_std.
