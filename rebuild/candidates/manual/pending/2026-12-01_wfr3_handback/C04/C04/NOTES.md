# C04 (wfr3), porter W3C04: notes

Pool: `w22/wfr3/pools/C04.tsv`, 35 units. Run dir: `batches/C04/` (9 binder rows, all ACCEPT).

## Results

| verdict | units |
|---|---|
| ported (8 units, 9 rows) | u1 0x004364C0, u2 0x008658B0, u10 0x009F6FE0, u12 0x00967650, u16 0x00A2D6C0, u18 0x00513830, u23 0x008EAC30, u25 0x00895DB0 (+ co-row 0x00895DE0) |
| header_lane (11) | u5, u6, u11, u13, u14, u17, u19, u21, u22, u26, u34 (exact declarations in FOLLOWUPS.tsv) |
| held (16) | u3, u4, u7, u8, u9, u15, u20, u24, u27, u28, u29, u30, u31, u32, u33, u35 |
| not_naming | 0 |

Each verdict's single reason is in VERDICTS.tsv.

## Routes per ported row

- **0x004364C0.** The call goes onto the `engine/CFadeInFadeOutBase.h` declarations (`?GetFadeInOutAlpha@CFadeInFadeOutBase@@QBEMXZ`). The self keeps the `CDisplayEngine_Methods` carrier (DEBT row_local_self; FOLLOWUPS has the out-of-line declaration that would drop it).
- **0x008658B0 and 0x009F6FE0.** Ported onto the `stlport/fable_containers.h` `vector::push_back`. For 0x008658B0, list `clear()` / `~list()` are declaration-only explicit specializations that keep the NEQ shared bodies out of the object (RHP23-2 for the destructor; ruling C04-1 for `clear()`).
- **0x00967650.** Moved onto `CIntelligentPointer<CThingObject>` and `<CThing>` with declaration-only specializations of the `(T*)` ctor (0x0065E133) and `operator=` (0x007B82C0). The row-local `CIntelligentPointerThing` and `CIntelligentPointerConstThing` models are gone. The carrier class stays (DEBT).
- **0x00A2D6C0.** Ported onto `engine/CMeshBankStateBlock.h`. The leaf is now the protected PDB spelling (MAE); HEAD emitted UAE, which is ruling C04-2.
- **0x00513830.** The header `__uninitialized_copy<CMapInfo*>` (`FABLE_STLP_OUTOFLINE_UNINIT_COPY`). The copy ctor is out of line through the `CMapInfo` LOADBINARY opt-in.
- **0x008EAC30.** No engine header exists for `NCreatureMode::CModeHoverBase`, so the row-local model was renamed in place (R522-7). The callee is `?UpdateHoverAnim@CModeHoverBase@NCreatureMode@@AAEXXZ`.
- **0x00895DB0 and 0x00895DE0.** The `COpenDoor_Retail` stand-in became `COpenDoor` (`??RCOpenDoor@@QBEXPAVCThing@@@Z`). The old-spelling census found that 0x00895DE0 also emits the stand-in, so it was added as a co-row.

## u19 (0x005150E0) was pulled on the definer link

The probe-3 header port read LEAF RAW_EQUAL 67/67, pk 0 NEQ and RELOCATION_MATCH. The definer link then failed.

- I wrote the expectation first: HEAD 0 / new 0 duplicates.
- The new set actually had 1 duplicate: `??4CMapInfo@@QAEAAV0@ABV0@@Z` is defined in both 00513bf0.obj and 005150e0.obj.
- The cause is COMDAT selection:
  - The new row instantiates the header's implicit `CMapInfo::operator=` as select ANY.
  - Landed 0x00513BF0 defines it out of line on a row-local model as select NODUPLICATES.
- The same pattern already exists at HEAD. Landed 0x00515090 (`std::fill<CMapInfo*>`) plus 0x00513BF0 links with 1 duplicate (`evidence/link_C04pre_00515090_preexisting.txt`).
- The rules require "0 new duplicates", so u19 is header_lane. FOLLOWUPS has the `FABLE_RETAIL_CMAPINFO_ASSIGN` opt-in declaring `operator=` out of line; it would fix all three rows.
- The draft, its evidence and the failed 10-row link are kept in `pulled_005150e0/`.
- The `??4CElement72_00513bf0` table delete was withdrawn with it. The stand-in is still emitted by HEAD 0x005150E0.

## Gates (at the post-C02+C03 HEAD; orig/ equals the fresh recheck payload, all 9)

- **vland --recheck-landed:** HEAD and new both RELOCATION_MATCH PASS, 9 of 9.
- **Strict (LANDVERIFY_STRICT_HEADERS):** HEADER_POLICY HEAD 2 (00967650, 00a2d6c0), new 1 (00967650, its carrier). Not worse.
- **Leaf objcmp:** RAW_EQUAL with equal relocation offsets for all 9.
  - 00a2d6c0 needs the UAE HEAD leaf: 65/65, `evidence/objcmp/00a2d6c0_uaehead.txt`.
  - `.drectve` equal for all 9.
- **name_gate:** better on every row (`evidence/name_gate/SUMMARY.txt`).
- **Purity:** genuine on both sides, 9 of 9.
- **pk_all --leaf:** 0 NEQ in every new object.
  - The u12 gained copies 004a96f0, 004a9760 and 004a9710 read EQ.
  - The u2 list `clear` and `~list` copies were removed with declaration-only specializations.
- **Definer link** (9 rows plus 8 landed definers: 004a96f0 00770050 004a9760 00513bf0 006804c0 0050d240 0050ea20 00410de0):
  - Expected 0/0, got HEAD 0 / new 0 (`evidence/link_C04b.txt`).
  - Planted control, a second 00895db0.obj: expected 1/1, got 1/1 (`link_C04bctl.txt`).
- **Old-spelling census (R522-6):** every stand-in token's landed emitters are batch rows (`evidence/oldspelling_census.tsv`). The CFadeInFadeOutBase_Methods token also appears in 0x00434A00, but only in a comment, and only the batch row emits the symbol. So the table line is deleted, as an NF517 duplicate of the witness 00652fa4 line.
- **apply_table --dry on a fresh copy:** delete 8, replace 4, misses 0. Multi-target lines 21 → 21, none new.
- **Tracker run 3** (9 rows, REPO_STABLE both runs; the expectation was written first in `evidence/expected_written_before_run3.txt`):
  - SPLIT_CLOSED 9, SPLIT_NARROWED 3, CHANGED 4, NEW_SPLIT 0.
  - Moves equal EXPECTED_MOVES.tsv exactly (12).
  - agree_pdb 32879 → 32889; split_fixable 3639 → 3632; standin 8386 → 8384; agree_std 5355 → 5356.
- **laymove:** 23 of 23 SAME_OFFSET (`evidence/layout/`).
- **land_check by import:**
  - screen OK, both for the run dir and for `batches/`.
  - results OK.
  - holds: no T3 column-2/3 mention and no open claim for any row. The locks are mine and are released at hand-back. The claim-tag check is the coordinator's.
  - The stale stage needs git, so it was not run. orig/ and head/payload.json were compared with a fresh recheck payload instead: equal.

## Prediction mismatches

- **Run 1 prediction (`evidence/expected_written_before_run1_10rows.txt`).** It put 008658b0 at agree_std (the tracker gives agree_pdb) and missed 009f6fe0 split_unknown → split_fixable. That move comes from the new self becoming a std spelling next to a remaining stand-in alias.
- **Run 3** matched its prediction exactly.

## T3

T3_PULL.tsv uses the line numbers at the current HEAD (the C02+C03 landing shifted them).

- **Close (7 lines):** 79, 86, 87, 97, 101, 658, 2804.
- **Pull and restore (6 lines):** 570, 571, 2721, 2796, 2833, 3236. These are relocation targets of 0x00967650 whose spelling does not change.
- **Line 102** (entry 6, 0x00513BF0) stays open with u19.

## Operations slips

- I typed `rm -f /dev/null` once; it was denied and nothing happened.
- I twice wrote `cp ... /dev/stdout >/dev/null`.
- rows.txt was one space-separated line until the land_check import showed that the convention is one address per line. It is fixed; the earlier tools read it either way.

## For the coordinator

- **Land these rows:** 004364c0 008658b0 009f6fe0 00967650 00a2d6c0 00513830 008eac30 00895db0 00895de0.
- **Tables:** apply TABLE_CHANGES.tsv (8 deletes, 4 replaces). HAND_TABLE_CHANGES and DESCRIPTIVE are empty. Relabel 3 lines.
- **Rulings:** C04-1 and C04-2 are in RULINGS_NEEDED.tsv.
- **Pre-existing duplicate:** 0x00515090 + 0x00513BF0 duplicate `??4CMapInfo` at HEAD today. The CMapInfo.h opt-in in FOLLOWUPS fixes that and unblocks u19.
- **Debt:** R-WFB1-TEST covers all 9 rows, since the HEAD tests are self-contained mocks.

## Final checks

- **Definer set, re-derived at the current HEAD.** Every symbol the 9 new objects define, looked up in the current `self_symbols.tsv`, is owned only by a batch row or by one of the definers in the link. The set is unchanged. 0x004A9710, a gained copy, has no landed owner; it reads EQ in pk.
- **Folder screen.** The land_check screen over the whole C04 folder flagged only `tools/__pycache__`, which was removed with clean.py.
- **rows/.** The top-level `rows/` matches `batches/C04/rows/`.
