# wfm4 OPIN gates (2026-12-02; WM4OPIN; no landing marker during any counted grade)

Scope:
- NEW 0x00700AE0 COpinionReactionManager::GetOpinions.
- One run dir, UNITS/OPIN, holding one unit `004538eb`: the owner COpinionSet::COpinionSet() and the header opt-in.

Landing order and checks:
- UNITS/OPIN lands first (land_all, HEADERS_OPIN.diff), then NEW (verify_and_land).
- Every NEW grade below was taken with FABLE_HDR_OVERLAY = UNITS/OPIN/HEADERS/rebuild/include, i.e. on top of the unit.
- HEAD at the final check:
  - engine/CTCCreatureOpinionOfHero.h is byte-equal to the copy the overlay was built from (cmp);
  - 00/45/COpinionSet_COpinionSet_004538eb.cpp is byte-equal to UNITS/OPIN/orig.

| gate | NEW 0x00700AE0 | unit 0x004538EB (HEAD -> new) |
|---|---|---|
| vland non-strict | RELOCATION_MATCH PASS (1322 B) | RM PASS -> RM PASS |
| vland strict (HEADERS+LEAF+RELOCS) | RELOCATION_MATCH PASS | RM PASS -> RM PASS |
| test | PASS (2048 cases); mutations `-1.25f` and `scaling -> 1.0f` FAIL | HEAD stand-in test -> real test on the engine header, PASS; mutation `OpinionValues(4)` FAIL (evidence/tests.txt) |
| leaf HEAD v new | - | RAW_EQUAL 33 B, 1 relocation (fill ctor 0x004516E7), NoDuplicates -> Any |
| name_gate | FAIL (1): 0x004365B0 only, R-WFM4-4 debt (below) | FAIL (2) -> FAIL (1): LOCAL_CLASS gone; 0x004516E7 split_unknown is pre-existing (self spelling, 2 -> 2) |
| purity (crawl/purity.py) | genuine (row and test) | genuine (row, test, header) |
| `.drectve` | - | EQUAL |
| pk_all `--leaf` | `# leaf ?GetOpinions@... source_a=yes`; 9 EQ, 61 NOADDR, 0 NEQ, no NOADDR with reach y | HEAD 1 EQ / 11 NOADDR -> new 2 EQ / 12 NOADDR; gained `??2@YAPAXIPAX@Z` EQ at 0x00405C10 (n,n) and the per-TU helper |
| laymove r3 | - | COpinionSet.OpinionValues 0 / 0 SAME_OFFSET; sizeof 12 / 12 SAME_OFFSET |

## NEW 0x00700AE0
- pk leaf-referenced copies: LowerBound 0x004365B0 EQ (y,y); `??0COpinionSet` 0x004538EB EQ (y,y), 33 = 33.
- Reach-y copies: fill_n 0x0043E060, `_Vector_base` 0x00450E3A, vector fill ctor 0x004516E7, all EQ (`--addrs` = evidence/pk_addrs.tsv).
- Size-pragma conditions (EXTRA_RULES 2026-11-20):
  - (1) Without FABLE_RETAIL_COPINIONSET_CTOR_SIZE_BODY the row object differs in exactly one COMDAT, `??0COpinionSet` 40 v 33. The other 76 symbols, the leaf among them, are RAW_EQUAL (evidence/condition1_nosizebody_v_row.txt).
  - The row's copy is RAW_EQUAL to the ported owner's (bytes and relocation symbol; evidence/copy_v_new_owner.txt).
  - (2) The owner row sets `#pragma optimize("s",on)` itself.
  - (3) The opt-in block ends with `optimize("", on)`; neither row carries a row-head optimize pragma before the include.
- **name_gate R-WFM4-4 debt (0x004365B0)**:
  - (a) The base tracker reads split_unknown with 9 spellings, and the sandbox with the unit and the row still reads 9 (UNITS/OPIN/evidence/tracker/moves.txt).
  - (b) The row's spelling equals the landed self's `// Leaf:` (00/43/CVectorMap_LowerBound_004365b0.cpp) character for character.
  - (c) It is the only FAIL. DEBT.tsv line 1.
- Every other callee is agree_pdb / agree_std. TransformForcedOpinion 0x00681790 and TransformOpinionFromHeroStats 0x006817C0 are new (symbol, target) pairs. They are the landed self spellings (agree_pdb, 1 spelling, egor + fablewin).
- Source:
  - engine headers only; no local class, no pragma, no volatile;
  - the dead define FABLE_RETAIL_CTCVILLAGEMEMBER is dropped (no header reads it: F-WFM2P1-7).
- Test (R-WFM4-1):
  - It compiles against the same engine headers and pastes the row text verbatim (checked equal).
  - It drives the row through instrumented stubs (TransformOpinionFromHeroStats, TransformForcedOpinion, GetPVillage, GetHeroStatsInOpinionFormat, vector<float>::operator=).
  - It checks outputs and call counts.
  - Change against wfm2: `values[0]` is now 1.75f. With the old data the crime branch's -1.5f always clamped to -1, so mutation n_m1 passed.

## Definer link (UNITS/OPIN/evidence/link: EXPECT.txt written first, then A-D)
- ext = 36 HEAD objects:
  - every landed row whose source names COpinionSet (33, minus the owner);
  - plus the landed definers of any symbol the NEW / new-owner objects define (00410de0 004365b0 00450e3a 004516e7 0057ef86).
  - All 36 were rechecked RM / MATCH PASS at HEAD.
- Census of GetOpinions definitions in rebuild/src/compiled: only 0x00701750.
- Census of every other symbol NEW defines (76, all pick-any `Any`; only the self is NoDuplicates): out-of-line definitions of
  GetCombinedOpinion, GetParentThing, GetRelativeOpinion, IsHeroEnemyBecauseOfCrime, PeekBypassesPersonality, PeekOpinionProduced,
  PeekPPersonalityDef, PeekRelativeEffect, the three StatGetInterfaceType, AddRef, COpinionSet / CArray<float> / CDefPointer members:
  none. HasTC (0x0064B1AC, 0x009334F0) and fabsf (0x008C7E50): `inline`, pick-any. GFLimitReturn<float>: the owner's explicit
  instantiation (pick-any). CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound: strong R3 copies in 0x0064BFBA, 0x00648820, 0x0093C2F0
  (const) and 0x00845B10 (non-const), all pre-existing; their HEAD objects were added to the link as ext2 (B2 / C2).
- **B2 (ext2 = ext + those 4, + new owner, then + NEW): added 1, exactly the GetOpinions pair**; the LowerBound strong pairs are in set 0
  (pre-existing). Planted control C2: added 1 (`??0COpinionSet` HEAD owner v 00678760), as written in EXPECT.txt before the run.
- Includers of the owner file (Option S thin rows, funclets): none in rebuild/src or rebuild/tests. No hash-keyed list names 0x004538EB.
- **B (new owner + ext, then + NEW): added 1, exactly `?GetOpinions@...` NEW v 00701750.** This is the R-WFM4-5 R3 pair. No `??0COpinionSet` pair and no other pair is added. EXPECT said 0; the pair was found here and ruled (COORDINATOR_RULING.md).
- Planted control C (B's set2 + HEAD owner obj): added 1, `??0COpinionSet` HEAD owner (strong) v 00678760, as expected.
- A (HEAD owner + ext, then + NEW): added 1, the same GetOpinions pair. The `??0COpinionSet` NEW v HEAD-owner pair EXPECT predicted is not listed separately: link reports one pair per symbol, and set 0 already has `??0COpinionSet` HEAD 004538eb v 00678760.
- D (ext + HEAD owner v ext + new owner): duplicates 4 -> 3. The port removes the HEAD LNK2005 `??0COpinionSet` 004538eb v 00678760 and adds none.
- The 3 duplicates in every set 0 are outside the unit: 0067c2f0 / 00678760, 00771a90 / 00771360, 00700320 / 007002a0.
- R-WFM4-5 conditions:
  - (1) census: above;
  - (2) 0x00701750's copy differs (visibility-only body, 138 v 1322 B; evidence/R3_copy_v_new.txt);
  - (3) the Option S probes, NOTES.md;
  - (4) DEBT / FOLLOWUPS lines;
  - (5) link B: exactly this one pair, planted control C stated.

## Header (HEADERS_OPIN.diff: +18 / -0)
- Every added line is inside `#ifdef FABLE_RETAIL_COPINIONSET_CTOR_SIZE_BODY` or `#if defined(..._CTOR_INDEX) && defined(..._CTOR_SIZE_BODY)`.
- Includer closure (hclosure.py): 66 rows.
- equiv_check HEAD v overlay: 0 / 66 differ. The old tree is given as an absolute path; with the relative path 0x0076CCE0 reads DIFF only through `__FILE__` in CThing.h's assert (F-WM4OPIN-4).
- Planted token (overlay plus one typedef): 66 / 66 flagged.
- Stratified objeq sample under the overlay, symcmp v HEAD objects, every symbol RAW_EQUAL:
  - 0x00678760 (CTOR_INDEX user), 68 symbols;
  - 0x00684420, 22;
  - 0x00701590, 51;
  - 0x0095EF80, 71;
  - 0x007020D0, 7.
  - 0x0076CCE0 under the overlay: RM PASS.
- No new header file, so RHP37-3 does not apply.

## Table, tracker, T3
- Table: the owner's one witnessed line (`??0?$vector@M...@QAE@IABMABV?$allocator@M@1@@Z` -> 0x004516E7, witness 004538eb) reproduces from the new object (call at +0x18).
  - TABLE_CHANGES and HAND_TABLE_CHANGES are empty, so `apply_table --dry` has nothing to apply; multi-target stays 21.
  - No spelling is dropped, so no old-spelling census is needed.
- Tracker (trk_sandbox25: sandbox HEAD v sandbox HEAD + unit + NEW), re-run on the tree after the 01:43 landing. EXPECTED_MOVES (header only = no move) was written first (evidence/tracker/EXPECTED_written_at.txt).
  - Result: 0 moves, 0 new splits.
  - Records changed with equal status and spelling count: 0x00700AE0 (landed n -> y), 0x00681790, 0x006817C0 (new witness).
  - Totals are identical on both sides: agree_pdb 32,907, split_unknown 6,161 (post-landing tree; the first run, before the 01:43 landing, gave the same 0 moves at agree_pdb 32,892).
- T3: no T3_PORT_QUEUE line names 0x004538EB or 0x004516E7 (UNITS/OPIN/T3_PULL.tsv is empty).
  - NEW's relocation target 0x004365B0 is named by lines 242, 2010, 2015 and 3211 (re-read after the 01:43 landing; 250 / 2019 / 2024 / 3222 before) (NEW/T3_PULL.tsv, all pull_and_restore, none answered).
  - Line 675 names 0x00701750, a landed binder this unit does not edit.
- Locks: 004538eb (WM4OPIN), released at hand-back. 00701750 was taken for the probe and released; it was never edited.
