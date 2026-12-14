# Pass 33 rows, kit g01: 24 new Codex pass 33 rows, staged and gated (2026-12-14)

Staged and gated; nothing landed. Base: HEAD c93f6c2da2. Built in a private worktree and gated by `land_check.sh` on a second clean
worktree at that HEAD (log `logs/land_check.log`). No script from the Codex package was run: the sources and tests are the files
`SELECTION.tsv` selects (`pending/2026-12-14_codex_pass33_return/`), read as text; one evidence-line edit (none in this kit).
**Landing order: g01, then g02** (g02's EXPECTED_MOVES were measured on a tree with g01 applied). Overview and the state of every
other row: `../README.md`, `../RECONCILE.tsv`.

## Rows
| Row | Catalog name | Leaf | Codex source | Bucket / extent | Grade (strict) | Flags |
|---|---|---|---|---|---|---|
| 0x00419880 | `NGlobalConsole::GetAbilityEnumFromString` | `?GetAbilityEnumFromString@NGlobalConsole@@YI?AW4EHeroAbility@@ABVCCharString@@@Z` | `rows/00419880/00419880.cpp` | B_NAMES / PAD | RELOCATION_MATCH PASS | - |
| 0x004A1CB0 | `CWorld::PreparePrimitivesForEngine` | `?PreparePrimitivesForEngine@CWorld@@UAEXABVCEnginePrimitivePrepareInfo@@@Z` | `rows/004a1cb0/004a1cb0.cpp` | A_BYTES_TEST / PAD | RELOCATION_MATCH PASS | - |
| 0x00589402 | `CTCInventory::GetStyleCardsListUIComponentPC` | `?GetStyleCardsListUIComponentPC@CTCInventory@@QAEXJJJPAVCComponent@NUISystem@@@Z` | `rows/00589402/00589402.cpp` | B_NAMES / EXACT | RELOCATION_MATCH PASS | - |
| 0x005A94BD | `CTCInventoryTrade::OpenInventory` | `?OpenInventory@CTCInventoryTrade@@UAEXXZ` | `rows/005a94bd/005a94bd.cpp` | A_BYTES_TEST / EXACT | RELOCATION_MATCH PASS | - |
| 0x005AC10E | `CTCInventoryTrade::ConstructActualBuyInventoryPC` | `?ConstructActualBuyInventoryPC@CTCInventoryTrade@@AAEXXZ` | `rows/005ac10e/005ac10e.cpp` | B_NAMES / EXACT | RELOCATION_MATCH PASS | - |
| 0x006224C0 | `CTCInventoryQuests::OpenInventoryPC` | `?OpenInventoryPC@CTCInventoryQuests@@UAEXXZ` | `rows/006224c0/006224c0.cpp` | B_NAMES / PAD | RELOCATION_MATCH PASS | - |
| 0x00671600 | `CThingCreatureDef::Transfer` | `?Transfer@CThingCreatureDef@@UAEXAAVCPersistContext@@@Z` | `rows/00671600/00671600.cpp` | A_BYTES_TEST / PAD | RELOCATION_MATCH PASS | /Gr |
| 0x006A6840 | `CThingPhysical::CHealthOverTimeHelper::Update` | `?Update@CHealthOverTimeHelper@CThingPhysical@@QAEXAAV2@@Z` | `rows/006a6840/006a6840.cpp` | A_BYTES_TEST / PAD | RELOCATION_MATCH PASS | - |
| 0x006BB4A0 | `CGameTimeManager::IsVillageTimeBetween` | `?IsVillageTimeBetween@CGameTimeManager@@QBE_NJJ@Z` | `rows/006bb4a0/006bb4a0.cpp` | A_BYTES_TEST / PAD | RELOCATION_MATCH PASS | - |
| 0x00701010 | `COpinionReactionManager::GetAttitudeOrReactionType` | `?GetAttitudeOrReactionType@COpinionReactionManager@@ABE?AW4EOpinionReactionType@@ABVCThing@@_NPB_NPBVCTCOpinionSource@@@Z` | `rows/00701010/00701010.cpp` | A_BYTES_TEST / PAD | RELOCATION_MATCH PASS | - |
| 0x00723E50 | `CTCPhysicsStandard::SetRHSetAsFlushOnNormal` | `?SetRHSetAsFlushOnNormal@CTCPhysicsStandard@@UAEXABVC3DVector@@@Z` | `rows/00723e50/00723e50.cpp` | B_NAMES / PAD | RELOCATION_MATCH PASS | - |
| 0x007C84F0 | `std::find<CThingGameObject **, CThingGameObject *>` | `??$find@PAPAVCThingGameObject@@PAV1@@std@@YIPAPAVCThingGameObject@@PAPAV1@0ABQAV1@@Z` | `rows/007c84f0/007c84f0.cpp` | A_BYTES_TEST / PAD | RELOCATION_MATCH PASS | /Gr |
| 0x007FF460 | `CTCDHeroSuit::StatGetInterfaceType` | `?StatGetInterfaceType@CTCDHeroSuit@@SI?AW4ETCInterfaceType@@XZ` | `rows/007ff460/007ff460.cpp` | A_BYTES_TEST / CODE_FOLLOWS_UNRECORDED | MATCH PASS | - |
| 0x00825F10 | `std::_Rb_tree_base<unsigned __int64, std::allocator<unsigned __int64>>::~_Rb_tree_base<unsigned __int64, std::allocator<unsigned __int64>>` | `??1?$_Rb_tree_base@_KV?$allocator@_K@std@@@std@@QAE@XZ` | `rows/00825f10/00825f10.cpp` | A_BYTES_TEST / PAD | RELOCATION_MATCH PASS | - |
| 0x0084E810 | `NCameraModes::CBase::AddSubComponent` | `?AddSubComponent@CBase@NCameraModes@@QAEXV?$CCountedPointer@VCSubComponentBase@NCameraModes@@@@_N@Z` | `rows/0084e810/0084e810.cpp` | A_BYTES_TEST / CODE_FOLLOWS_RECORDED_START | RELOCATION_MATCH PASS | /Gr |
| 0x00856310 | ``anonymous namespace'::ProcessWeaponTrailPointsToIncludeCylinderCloseToCreatureAxis` | `?ProcessWeaponTrailPointsToIncludeCylinderCloseToCreatureAxis@?A0xb3bb2fef@@YIXAAV?$vector@U?$pair@VC3DVector@@V1@@std@@V?$allocator@U?$pair@VC3DVector@@V1@@std@@@2@@std@@ABVCThing@@@Z` | `rows/00856310/00856310.cpp` | A_BYTES_TEST / PAD | RELOCATION_MATCH PASS | - |
| 0x00858E00 | ``anonymous namespace'::GetHelperPointNamesFromStrikeEventName` | `?GetHelperPointNamesFromStrikeEventName@?A0xfcab76fa@@YIXABVCCharString@@AAV?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@_N22@Z` | `rows/00858e00/00858e00.cpp` | A_BYTES_TEST / PAD | RELOCATION_MATCH PASS | - |
| 0x00873690 | `NCameraModes::CFirstPerson::Update` | `?Update@CFirstPerson@NCameraModes@@UAEXXZ` | `rows/00873690/00873690.cpp` | B_NAMES / PAD | RELOCATION_MATCH PASS | - |
| 0x00879680 | `NCameraModes::CProjectileWeapon::GetPhiForPosition` | `?GetPhiForPosition@CProjectileWeapon@NCameraModes@@ABEMABVC3DVector@@@Z` | `rows/00879680/00879680.cpp` | B_NAMES / PAD | RELOCATION_MATCH PASS | /Gr |
| 0x008AF990 | `CombatDialogueManager::GetBestSpeechForCreature` | `?GetBestSpeechForCreature@CombatDialogueManager@@QBEKABVCThingCreatureBase@@0ABVCCombatManager@@@Z` | `rows/008af990/008af990.cpp` | B_NAMES / EXACT | RELOCATION_MATCH PASS | - |
| 0x0092F310 | `CAIStateGroup_MinionReactToPlayerInteraction::GetGossipPhrase` | `?GetGossipPhrase@CAIStateGroup_MinionReactToPlayerInteraction@@QAE_NAAK@Z` | `rows/0092f310/0092f310.cpp` | A_BYTES_TEST / PAD | RELOCATION_MATCH PASS | - |
| 0x00985D50 | `CAIStateGroup_OpinionReactionRoot::ShoutAweUpdate` | `?ShoutAweUpdate@CAIStateGroup_OpinionReactionRoot@@AAE_NXZ` | `rows/00985d50/00985d50.cpp` | A_BYTES_TEST / PAD | RELOCATION_MATCH PASS | - |
| 0x00986B10 | `std::_List_iterator<CClass *, std::_Const_traits<CClass *>>::_List_iterator<CClass *, std::_Const_traits<CClass *>>` | `??0?$_List_iterator@PAVCClass@@U?$_Const_traits@PAVCClass@@@std@@@std@@QAE@ABU?$_List_iterator@PAVCClass@@U?$_Nonconst_traits@PAVCClass@@@std@@@1@@Z` | `rows/00986b10/00986b10.cpp` | A_BYTES_TEST / CODE_FOLLOWS_UNRECORDED | MATCH PASS | - |
| 0x0099E750 | `_global::GFHexCharStringToInt` | `?GFHexCharStringToInt@@YIKABVCCharString@@@Z` | `rows/0099e750/0099e750.cpp` | A_BYTES_TEST / PAD | RELOCATION_MATCH PASS | - |

All 24 are Codex rows not in the catalog; all 24 have a manifest line (16 relabelled from placeholders to the leaf's demangled name,
`MANIFEST_RELABEL.tsv`), none is a new start (`BOUNDS.tsv` header only). Names: every leaf is in a PDB name set or is an STLport
instance (agree_std), except 0x00825F10 `std::_Rb_tree_base<unsigned __int64>::~_Rb_tree_base`, which takes Codex's DESCRIPTIVE line
(basis `style`). Codex's NEW_NAMES lines for these addresses are the leaves themselves (`SELF_SYMBOLS.tsv`).

## What `land_check.sh` writes
- 48 files (`FILES.tsv`, sha1 checked): 24 sources under `rebuild/src/compiled`, 24 tests under `rebuild/tests`.
- `tools/apply_new_rows.py NEW_ROWS.tsv`: 24 catalog entries (CRLF and BOM kept; `CompilerFlags` = `/O2 /Oy /W3` + the row's extra
  `// Flags:`), 24 oracle lines (`auto-re-candidates.tsv`, bytes cut from the retail exe at STATUS `true_extent`), manifest lines only
  for new starts (none here).
- `MANIFEST_RELABEL.tsv` through `coordinator/relabel_tab.py` (catalog Module, functions.tsv, oracle name), `c32book.py bounds`.
- `GAPS.tsv` -> `rebuild/manifest/manifest-gaps.tsv`: the code after the two extent rows of this kit (Codex answers section 7):
  0x007FF460 (6 B; following code 0x007FF470.., likely the CIsSuitPartType ctor and predicate), 0x00986B10 (13 B; following code
  0x00986B20.., the list iterator `operator*` / `operator++`).
- `TABLE_CHANGES.tsv`: 35 adds (the relocation identity pairs of the rows that the table lacks; an add the tree already has is skipped,
  so g01 / g02 land in either order); `SELF_SYMBOLS.tsv` 24 lines; `DESCRIPTIVE.tsv` 1 line; `LABELS.tsv` -> `ghidra_out/labels_pass33_rows_g01_<day>.tsv`.
- Booking: `c32book.py book` drops the rows from `UNMATCHED_ROWS.tsv` (16) and `UNMATCHED_NOW.tsv` (15) and marks 16 pass 32
  `RESERVED.tsv` notes landed; `BOOK_EXTRA.txt` drops the four UNMATCHED_NOW orphans that are not function starts:
  0x004199C0 (mid-instruction inside 0x00419880, this kit), 0x007FA26C (inside landed 0x007FA230), 0x00A43E30 (inside landed
  0x00A43DF0), 0x0132D470 (outside .text, `function_partition/ROW_NOT_START.tsv`).

## Gates (`land_check.sh` on a clean worktree at c93f6c2da2; `logs/`)
| Gate | Result |
|---|---|
| Grade + test, strict headers + strict leaf (`recheck.py --with-includers`) | 24 / 24 MATCH or RELOCATION_MATCH, test PASS; no swept flag or pragma (`vland_strict.log`) |
| Byte purity | no `__asm` / `naked` / `_emit` in any staged source or test |
| pk_all `--leaf` | EQ 396, NOADDR 1453, **NEQ 0** (`pk/`) |
| vtgate2 | 3 objects define a vftable: 3 GATE2 OK (`VT.txt`) |
| Real VC7.1 link (`c32x/work/lnk.py`) | the 24 row objects + 224 landed definers of the symbols they define (`DEFINERS.txt`, compiled with their catalog flags) v the definers alone: 31 v 26 LNK2005 lines, **0 new LNK2005 symbols**: every symbol the row link reports is one the definers' own link reports (HEAD's existing duplicates, reported against more objects; `LINK_new.txt` empty) |
| Tracker (`naming_status --dump-rec`, before v after) | 16 status moves == `EXPECTED_MOVES.tsv` (13 `-` -> agree_pdb, 2 -> agree_std, 1 -> agree_descriptive); no address gains a spelling |
| Table | 35 adds, 0 misses; multi-target 20 -> 20 |
| Residual binders | no table line is deleted, replaced or rewitnessed: nothing to census |

Last line of a passing run: `P33_G01_GATES_PASS`. Env: `S` (lane root); `BATCH` names the batch for the RESERVED note (default
`<day>_landing_pass33_g01`).

## Notes
- 0x004A1CB0 lands without the particle-family respell units Codex filed under `rows/004a1cb0/respell/` (they failed LINK / NOT_SAME in
  the naming sweep, `naming/NOT_APPLIED.tsv`, and stay open as Codex answers section 3 says): the row's own gates pass without them and the
  tracker shows no new split.
- Devices carried over from Codex's sources, each with precedent: row-level size pragmas (`optimize("s"/"t"/"y")`, the owner TU's settings:
  0x00589402, 0x005A94BD, 0x005AC10E), the NF349 size-body opt-in and `// Inline-budget:` regions in 0x006224C0, a self-address helper
  (nf86 form) in 0x00879680, `// Inline-budget:` lines in 0x008AF990 / 0x0092F310.
