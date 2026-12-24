# C_SIG_5: FetchGoods, the marker vector of CTCInventoryMap and the level loader step use the shared classes, 9 landed rows

Account C kit (builder CB4), built from the edits of rows that C_SIG_2 and C_SIG_3 had left open. Built at BASESHA. Gated at GATEDSHA. Three shared headers change, both add-only and off by default (item 3).

**Problem.** These landed functions had their own copies of the classes that they use, and most of them an own name made from such a copy. The callers with the PDB names could not find them.

**Not a plain rename.** In these rows more than the spelling of a name changes:

1. **Fetching goods.** 0x00915890 is `CAIStateGroup_MoveGoodsBase::FetchGoods` with the parameters of the PDBs (Ego_r.pdb 0x009393E0, FableWin.pdb 0x02BA4820): protected, `std::vector<const CCharString*>` in place of a vector of numbers, `const CAIFilterBase&`, `const CThing*`. The landed 0x00943CF0 calls it by this name already. It builds a `CCreatureAction_PickUpGoods`, not a `CCreatureAction_FetchGoods`, which exists in no PDB. 0x00916590 is the constructor of that action. 0x00917130 `CAIStateGroup_ThrowLogsOnFire::Update` calls both `FetchGoods` and `PlaceGoods`, and `GetPNearestFreeLogPile` and `GetPNearestBonfire`, by their PDB names; its own copy of the vector and of the class is gone.

2. **The marker vector.** 0x00619050 and 0x00619220 are the two `resize` functions of `std::vector<CTCInventoryMap::CUIMiniMapMarker>`, 0x006193B0 is `CPersistContext_TransferableVector<CTCInventoryMap::CUIMiniMapMarker>::Resize`, slot 1 of the class table 0x01257164. All three are instances of the shared templates. 0x006194A0 calls 0x00619220 by this name. The two-argument `resize` has the default marker by value in both PDBs, whose STL is another one. Fable.exe passes its address (0x00619242 `lea eax,[esp+4]`, 0x00619246 `push eax`, 0x00619272 `call 0x00619050`; `ret 8` at 0x00619086), so the parameter is `const T&` as in STLport 4.6, and the name is on the descriptive list.

3. **The headers.** With the switch off the text is the text at HEAD, and no unit outside the kit sets a new switch.

| Header | New switch | Rows that set it |
|---|---|---|
| engine/CCreatureAction_PickUpGoods.h | `FABLE_RETAIL_CCREATUREACTION_PICKUPGOODS_CTOR` | 0x00915890 0x00916590 |
| engine/CLevelLoader.h | `FABLE_RETAIL_CLEVELLOADER_OBJECT_FRIEND` | 0x006C2710 |
| engine/NCreatureMode_CModeSitFloor.h | `FABLE_RETAIL_NCREATUREMODE_CMODESITFLOOR_INLINE_CTOR` | 0x0090F830 |

4. **0x006C2710 `CLevelLoader::ProcessHoverAnimQueue`** uses engine/CLevelLoader.h in place of its own two classes. `CObject::Load` is private in both PDBs, so the header names `CLevelLoader` as a friend behind the new switch.

5. **0x0090F830 `CAIStateGroup_MinionListenToStory::SitDown`** had seven class models of its own, among them a mode `CModeSitListen` that exists in no PDB. The mode is `NCreatureMode::CModeSitFloor` (class table 0x01267BBC) and the filter is `CAnimFilterAnyGroup`. The function has the text of the landed 0x008A8C60 `CGameScriptInterface::EntitySetAsSittingOnFloor`, but Fable.exe has the constructor of the mode inside it; the header gives that body behind the new switch. Under that switch the destructor of the mode is the implicit one, as `CModeSitBench` in the same header has it, so the deleting destructor in this unit equals its home 0x00740010, and that of `CAnimFilterBase` equals 0x0041CCE4. Fable.exe shows the body there: the call of the base constructor 0x008D7CA0 at 0x0090F8A2, the store of the class table 0x01267BBC at 0x0090F8AA, the one of the filter (0x01267568) at 0x0090F8B2 and the call of `CCRC::Calc` 0x004014A0 at 0x0090F8E5; no call of 0x008AC3C0. The object of 0x0090F830 holds one more copy of the constructor, 38 bytes, pick-any. Nothing in the object calls it, and it is equal to the landed home 0x008AC3C0 in bytes and callees. Only that copy calls the copy of `CAnimFilterOfGroup::CAnimFilterOfGroup`, 80 bytes, which is equal to 0x0073E8F0. The home 0x008AC3C0 stays as it is, a strong definition with two calls in Fable.exe (0x008A8D6B, 0x009394BE). STEP6BLINE

6. **Every own name that changes**, with its address in both PDBs and every call site of Fable.exe. `none` means that the name stands in the other PDB only; twice `none` marks a descriptive name (DESCRIPTIVE.tsv). `*` row of this kit, `+` landed row outside that has the new name already, `!` landed row outside with another name, `at .. ?` call site in a function that is not landed.

| Function | Name at HEAD | New name | Ego_r.pdb | FableWin.pdb | Call sites in Fable.exe |
|---|---|---|---|---|---|
| 0x00619050 | `?resize@CRetailVector_elem28@@QAEXKABUSElement28@@@Z` | `?resize@?$vector@VCUIMiniMapMarker@CTCInventoryMap@@V?$allocator@VCUIMiniMapMarker@CTCInventoryMap@@@std@@@std@@QAEXIABVCUIMiniMapMarker@CTCInventoryMap@@@Z` | none | none | 0x006193B0*, at 0x00619272? |
| 0x00619220 | none | `?resize@?$vector@VCUIMiniMapMarker@CTCInventoryMap@@V?$allocator@VCUIMiniMapMarker@CTCInventoryMap@@@std@@@std@@QAEXI@Z` | 0x00669020 | 0x020D1FB0 | 0x006194A0! |
| 0x006193B0 | `?Resize@CPersistContext_TransferableVector@@UAEXJ@Z` | `?Resize@?$CPersistContext_TransferableVector@VCUIMiniMapMarker@CTCInventoryMap@@@@EAEXJ@Z` | 0x00669340 | 0x020C4D30 | data 0x01257168 |
| 0x00915890 | `?FetchGoods@CAIStateGroup_MoveGoodsBase@@QAE_NV?$CIntelligentPointer@VCThing@@@@MUCLongVector@@PAUCAIFilterBase@@PAVCThing@@@Z` | `?FetchGoods@CAIStateGroup_MoveGoodsBase@@IAE_NV?$CIntelligentPointer@VCThing@@@@MV?$vector@PBVCCharString@@V?$allocator@PBVCCharString@@@std@@@std@@ABVCAIFilterBase@CAIStateGroupBase@@PBVCThing@@@Z` | 0x009393E0 | 0x02BA4820 | 0x00917130*, 0x00943CF0+ |
| 0x00916590 | `??0CCreatureAction_PickUpGoods@@QAE@PAVCThingCreatureBase@@PAVCThing@@ABVCCharString@@@Z` | `??0CCreatureAction_PickUpGoods@@QAE@AAVCThingCreatureBase@@AAVCThing@@ABVCCharString@@@Z` | 0x0093A290 | 0x02BA5340 | 0x00915890* |
| 0x00916EF0 | `?PushBack_dword_00916ef0@CRetailVector_dword@@QAEXABJ@Z` | `?push_back@?$vector@PBVCCharString@@V?$allocator@PBVCCharString@@@std@@@std@@QAEXABQBVCCharString@@@Z` | none | none | 0x00917130* |

7. **9 rows use more shared headers**, with switches that exist already, or those of the headers in item 3, in place of declarations of their own:

| Headers | Rows |
|---|---|
| engine/CTCInventoryMap.h | 2: 0x00619050 0x00619220 |
| engine/CPersistContext_TransferableVector.h, engine/CTCInventoryMap.h | 1: 0x006193B0 |
| engine/CLevelLoader.h | 1: 0x006C2710 |
| engine/CAIBrain.h, engine/CAIStateGroup_MinionListenToStory.h, engine/CAnimFilterAnyGroup.h, engine/CAnimationEntry.h, engine/CCountedPointer.h, engine/CCreatureAction_SitDown.h, engine/CThingAICreature.h, engine/EAIAction.h, engine/NCreatureMode_CModeSitFloor.h, fable_string.h, stlport/fable_containers.h | 1: 0x0090F830 |
| engine/CAIBrain.h, engine/CAIStateGroupBase.h, engine/CAIStateGroup_MoveGoodsBase.h, engine/CCreatureAction_PickUpGoods.h, engine/CTCCrateStack.h, engine/CTCUserActionPointBase.h, engine/CThingAICreature.h, engine/CThingCreatureBase.h, engine/fable_ai_action_enums.h, fable_string.h, stlport/fable_containers.h | 1: 0x00915890 |
| engine/CCreatureAction_PickUpGoods.h, engine/CIntelligentPointer.h, engine/CSoundPair.h, engine/CThingCreatureBase.h, fable_string.h | 1: 0x00916590 |
| stlport/fable_containers.h | 1: 0x00916EF0 |
| engine/CAIBrain.h, engine/CAIStateGroup_ThrowLogsOnFire.h, engine/CTCCarrying.h, engine/CThingAICreature.h, engine/CThingCreatureBase.h, engine/fable_ai_action_enums.h, fable_string.h, stlport/fable_containers.h | 1: 0x00917130 |

**Direction of the names.** Every changed own name, callee and data name was compared with the name sets of Ego_r.pdb, FableWin.pdb and Ego_d.pdb. No old name is in a PDB where the new one is not.

**Signatures.** Every name that stands in no PDB name set was compared with the PDB names of the same function and class. None.

**Rows (9)**


**Own functions.** All 9 rows are byte-equal to Fable.exe, with the same callees.

**Checks before the gate.** Kit applied at PREBASE: STEPS
Class tables, gate step 6: STEP6. Behaviour tests, `logs/kit_tests.log`: TESTLINE.

**Predicted tracker moves.** `EXPECTED_MOVES.tsv` was predicted before the build. Lines that the pre-check showed to be wrong were corrected for the cause in this table, and for no other reason:

MOVESTABLE

**Open, as at HEAD.** 0x00AEB2D0 `CParticleEmitterList::FindVisible` has a list class of its own.

**Not checked.** The order of functions in a linked image.

## Landing

- Queue subject: `land: FetchGoods, the marker vector and the level loader step use the shared classes, 9 rows (C_SIG_5)`
- Body: `FetchGoods, PickUpGoods, the log carrying state group, the marker vector of CTCInventoryMap and the queue step of the level loader and the listening state group use the shared class headers in place of local copies and take the names of Ego_r.pdb and FableWin.pdb.`
