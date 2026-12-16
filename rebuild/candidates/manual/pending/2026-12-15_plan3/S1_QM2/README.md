# S1_QM2: the CQuestManager.h header round, second kit

PLAN4 wave 1, agent B, item B4 (N3's S1 round 5 prep, `$S/sweep5/qm2_prep/`, carried on after S1_QM1 landed as 3d0bc19992).
**Tracker moves: 3**, equal to the gate's step 8. Header claim sent to the coordinator before staging.

## Rows

| row | name (PDB) | what changed | proof | tracker |
|---|---|---|---|---|
| 0x004B43D0 | `?DeactivateQuest@CQuestManager@@QAEXABVCCharString@@K@Z` (self unchanged) | ported onto engine/CQuestManager.h (prep); the private overload it calls now binds the PDB `?DeactivateQuest@CQuestManager@@AAEXV?$CCountedPointer@VCActiveQuest@CQuestManager@@@@K@Z` (Ego_r + FableWin; the landed self of 0x004B3A20) instead of `...QAEXV?$CCountedPointer@UCActiveQuest@@@@K@Z`; `Compare_00411570` -> `?Compare@?$CBasicString@D@@KIJPBD0@Z` | regrade RELOCATION_MATCH PASS (strict); LEAFEQ (2 callee pairs) | **0x004B3A20 split_fixable -> agree_pdb** |
| 0x004AF6D0 | self respelt to `?SetQuestWorldMapOffset@CQuestManager@@QAEXABVCCharString@@ABVC2DCoordI@@@Z` (Ego_r + FableWin; binder 0x00891860 already spells it) | ported (prep); was `?SetQuestWorldMapOffset@CQuestManagerRetail@@...` | RELOCATION_MATCH PASS; LEAFEQ (self + Compare) | **0x004AF6D0 split_fixable -> agree_pdb** |
| 0x004AF3C0 | self respelt to `?GetRegisteredQuestFromIndex@CQuestManager@@QBEABVCCharString@@J@Z` (Ego_r release\quest_manager.obj proc 8 + FableWin) | one round: ported onto the typed RegisteredQuestNames (+0x2C) of the SAVEGAMESTATE layout; the out-of-range result is `CCharString::NullString` (0x013BD804, was `g_EmptyQuestName`) | RELOCATION_MATCH PASS (38 B); LEAFEQ (self + datum) | none: 0x004AF3C0 keeps `CQuestManager_Retail@@QAEABV` from binders 0x00893610 / 0x00893870 (3 -> 2 spellings); 0x013BD804 4 -> 3 spellings |
| 0x005FD0F0 | self unchanged (`?FindQuestsForActiveRegion@CTCInventoryMap@@AAEXXZ`) | one round: the row's local CActiveQuest model (and its list node types) now nest in its existing local CQuestManager model, so the out-of-line ContainsRegion call binds the PDB `?ContainsRegion@CActiveQuest@CQuestManager@@QBE_NABVCRegion@@@Z` (the self of 0x004AFD80) instead of `?ContainsRegion@CActiveQuest@@...`. A move in place of models the row already carries (no new model; HDR_AS_HEAD, same warning classes as HEAD, 1e: 0 gained) | RELOCATION_MATCH PASS (plain headers, HDR_AS_HEAD); LEAFEQ (1 callee pair) | **0x004AFD80 split_fixable -> agree_pdb** |

Header: `engine/CQuestManager.h`, guarded add-only opt-ins (declarations only; the FABLE_STATIC_ASSERT_AT lines carry pinned numbers):
`FABLE_RETAIL_CQUESTMANAGER_DEACTIVATEQUEST_PRIVATE` (0x004B3A20's private overload), `FABLE_RETAIL_CQUESTMANAGER_SETQUESTWORLDMAPOFFSET`
(0x004AF6D0), `FABLE_RETAIL_CQUESTMANAGER_GETREGISTEREDQUESTFROMINDEX` (0x004AF3C0, needs SAVEGAMESTATE). Step 4b: 191 includers, 3 differ,
all kit rows.

Hand-assembled kit (`logs/qm2_kit.py`): respell_batch's build stops when a header includer does not prove by whole-object equality, and
0x004B43D0's class model changes on a non-self row, so the gate proves every row by LEAFEQ (step 7d) instead of RENAME (RENAME.tsv empty).

## Dropped in the round (T3 lines added)

- **0x004AFDD0** CQuestManager::IsActiveQuestInRegion: ported (RELOCATION_MATCH, test PASS, LEAFEQ PASS; the lane copy is in
  `logs/dropped_004afdd0/`), but its object emits a pick-any `?ContainsRegion@CActiveQuest@CQuestManager@@QBE_NABVCRegion@@@Z` (the inline
  ContainsRegion of the ACTIVEQUEST_REGIONLOCK block), comdat_cmp IDENTICAL to landed 0x004B01B0's copy, NEQ to retail 0x004AFD80 (45 v
  41 B), while the home 0x004AFD80 emits that symbol NODUPLICATES. Gate run 2 stopped at 6b (CLASH, S2_SUBDEF-4;
  `logs/dropped_004afdd0/gate_run2_6b_clash.txt`). Budget: one round, so a T3 line; the fix is the home's selection first. Note for the
  coordinator: the landed 0x004B01B0 carries the same pick-any copy against the strong home at HEAD.
- **0x004B0540**, **0x004B14F0**: T3 lines without a build (CThing / CTCQuestCard needed; list<CQuestCard> insert binds the STLport
  stand-in 0x004B99E0).
- **0x005FD0F0** full port: T3 line (vector<C2DCoordI> STLport instance 0x00618550, three spellings, whole type with 0x005FD1D0 / 0x0063EB20).
- **0x0056A980**: no build and no new line; the existing T3 line `S1_SIG5 0x0056A980 header port (binder)` covers it (411 lines of local
  CCharString / CWideString / CBoast / map models).

## Gate (`logs/gate_S1_QM2.log`): KIT_S1_QM2_GATES_PASS

At 2da40eccac, agent B's worktree, the kit's stub land_check.sh. 131 s.

| step | result |
|---|---|
| 1 / 1e | include_gate clean (0 includer lines); header policy 0 gained warnings, 1 note |
| 3 / 3c / 3d | 3 deletes; multi-target 44 -> 44, none new; self_symbols at 2+ addresses 1,026 -> 1,026; 7 removed symbols (in run 2), 0 landed definers or referrers |
| 3b | residual binders 0 (two RESIDUAL_OK lines: the text hits of `CQuestManager::DeactivateQuest` and `CActiveQuest::ContainsRegion` are other overloads and PDB spellings; the dry run leaves 0x004B3A20 and 0x004AFD80 one spelling each) |
| 4 / 4b | 4 / 4 RELOCATION_MATCH with PASS (strict headers + strict leaf; 0x005FD0F0 HDR_AS_HEAD); header equivalence: kit rows only |
| 5 | pk_all EQ 12, NOADDR 29, NEQ 0; no-home pick-any copies gained 20, all unreached and listed (`logs/NOHOME_gained.txt`: STLport list iterator and CCountedPointer / CCharString inline copies), 0 stopping |
| 6b | 0 clashes; 2 new selves; definer census 0 outside definers; **no OUTSIDE lines** |
| 7d / 7b | LEAFEQ PASS x4; owner link 4 objects: 0 LNK2005, 0 LNK1169, gained 0 |
| 8 | **moves 3, expected 3** (0x004AF6D0, 0x004AFD80, 0x004B3A20: split_fixable -> agree_pdb); 0 addresses gain a spelling; T3 lines added 4 |

Passed / failed / unopened by kind: header-round rows 4 passed (2 prepared, 2 of 3 one-round rows), 1 failed (0x004AFDD0, 6b clash),
3 not built (T3 / existing line). Multi-target unchanged; step 3c unchanged; LNK2005 0 (no static pair). N1_TOOLS3 lines: NEQ 0, no
bookings, 20 listed no-home copies.

## T3

- Added (T3_ADD.tsv, 4): 0x004B0540, 0x004B14F0, 0x005FD0F0 (full port), 0x004AFDD0.
- Fixed, for the coordinator to strike (read by content): `nf304 0x004B3A20 port` (binder 0x004B43D0's global CActiveQuest: now on the
  header) and `nf386 0x004B3A20` (the same made-up spelling, now gone).
- Proposed strike: `nf294 0x004b73a0` (entry 37, global CBoast): superseded by `plan3_K03 0x004B1720`; 0x004B73A0's row already defines
  the PDB copy-ctor self on the header, and its remaining spellings come from 0x004B1720 (K03) and 0x0056CB60 (the K03 pair-helper family).
- Still open, not touched: `nf289 0x004af3c0` (binder 0x00893610's CQuestManager_Retail class), `nf294 0x00411570`.

## Landing block

- Queue subject: `land: S1_QM2, the CQuestManager.h round two: DeactivateQuest's private overload, SetQuestWorldMapOffset, GetRegisteredQuestFromIndex on the header, ContainsRegion nested, 3 tracker moves`
- Body: `PLAN4 agent B (S1 round 5 prep). engine/CQuestManager.h gains three guarded declaration-only opt-ins. 0x004B43D0, 0x004AF6D0 and 0x004AF3C0 move onto the header (two self respells to the Ego_r + FableWin names); 0x005FD0F0 nests its local CActiveQuest model so ContainsRegion binds the PDB spelling. 0x004B3A20, 0x004AF6D0 and 0x004AFD80 go split_fixable -> agree_pdb. 0x004AFDD0 is a T3 line (6b clash with the strong home 0x004AFD80).`
