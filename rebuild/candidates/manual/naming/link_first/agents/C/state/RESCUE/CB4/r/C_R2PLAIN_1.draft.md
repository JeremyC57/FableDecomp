# C_R2PLAIN_1: 70 landed rows call the functions of the STLport tree and of CModeBase by their real names

Account C kit (builder CB4), built from the edits of reader R2 (sheet R2_PLAIN_1). Built at BASESHA. Gated at GATEDSHA. No shared header changes.

**Problem.** Callers had made-up names for functions that are landed under their right names, so a link left the reference open. 0x0042A34E had four of them, among them `Helper_0042a34e` and `_Unlink_0042a34e`.

**Not a plain rename.** In these rows more than the spelling of a name changes:

1. **43 rows erase a tree node.** They call 0x0042A34E, `std::_Rb_global<bool>::_Rebalance_for_erase`, by the declaration in stlport/fable_map.h. 0x00783240 and 0x0079E580 also take the tree itself from there; they call `_M_find` 0x00782E90, and `find` and `insert_unique` of `set<CThing*>`.

2. **13 `FrameUpdate` functions of creature modes** call the base function `CTCCreatureModeManager::CModeBase::FrameUpdate`. Each had a class `CModeBase` of its own; now they use engine/CTCCreatureModeManager.h.

3. **Seven constructors of `CIntelligentPointer<T>` use engine/CIntelligentPointer.h.** The class table of each object names the deleting destructor in slot 0 now, as the table of Fable.exe does. COPYLINE

4. **Rows that become thin rows.** Each includes the unit that defines the function; that object emits it with the bytes of Fable.exe, so the class body is not written twice:

| Row | Unit |
|---|---|
| 0x006C5410 | 0x006C6990 |
| 0x00C2BC60 | 0x00C2BCF0 |
| 0x00C2BC80 | 0x00C2BD40 |
| 0x00C362D0 | 0x00C363E0 |
| 0x00C36D60 | 0x00C36E00 |

5. **64 rows use more shared headers**, with switches that exist already, in place of declarations of their own:

| Headers | Rows |
|---|---|
| stlport/fable_map.h | 44: 0x0045DEBA 0x004C36C0 0x004C66A0 0x00528300 0x005285D0 0x00528B00 0x0052DE10 0x0052DEC0 0x0052DF90 0x00535160 0x00535580 0x005E8DD0 0x00623A00 0x00624080 0x006C7530 0x006C7CA0 0x006D3CA0 0x006D4110 0x006E6E50 0x006F0930 0x006F0C30 0x006F1890 0x00776F60 0x00782F60 0x00783240 0x0079E580 0x0079F030 0x0079F260 0x007E9160 0x008131B0 0x0082EFE0 0x0082F020 0x0082F2D0 0x0082F350 0x008351B0 0x00883230 0x00883450 0x00990070 0x00990190 0x009D7630 0x009D7A50 0x009F0E30 0x00A21520 0x00A21A50 |
| engine/CTCCreatureModeManager.h | 9: 0x008D6620 0x008D88A0 0x008D9350 0x008DA610 0x008DB240 0x008DB460 0x008E07F0 0x008E10E0 0x008E1670 |
| engine/CTCCreatureModeManager.h, engine/ETCInterfaceType.h | 2: 0x008D9410 0x008E0990 |
| engine/CTCCreatureModeManager.h, engine/CThing.h, engine/ETCInterfaceType.h | 1: 0x008DFFD0 |
| engine/CTCCreatureModeManager.h, engine/CThing.h | 1: 0x008E0730 |
| engine/CIntelligentPointer.h, engine/CThing.h, fable_string.h | 1: 0x0056C860 |
| engine/CIntelligentPointer.h, engine/CThingAICreature.h, fable_string.h | 1: 0x0050F3F0 |
| engine/CIntelligentPointer.h, engine/CParticleEmitter.h | 1: 0x00655318 |
| engine/CIntelligentPointer.h, engine/CThingMarker.h, fable_string.h | 1: 0x0065E21E |
| engine/CIntelligentPointer.h, engine/CThingTrackNode.h, fable_string.h | 1: 0x0065E15D |
| engine/CIntelligentPointer.h, engine/CThingCreatureBase.h, fable_string.h | 1: 0x00668C30 |
| engine/CIntelligentPointer.h, engine/CThingSoundEmitter.h, fable_string.h | 1: 0x0066C0C0 |

**Direction of the names.** Every changed own name, callee and data name was compared with the name sets of Ego_r.pdb, FableWin.pdb and Ego_d.pdb. No old name is in a PDB where the new one is not.

**Signatures.** Every name that stands in no PDB name set was compared with the PDB names of the same function and class. None has a PDB name of the same function and class with another signature.

**Rows (70)**


**Own functions.** All 70 rows are byte-equal to Fable.exe, with the same callees.

**Checks before the gate.** Kit applied at PREBASE: STEPS
Class tables, gate step 6: STEP6. Behaviour tests, `logs/kit_tests.log`: TESTLINE.

**Predicted tracker moves.** `EXPECTED_MOVES.tsv` was predicted before the build. Lines that the pre-check showed to be wrong were corrected for the cause in this table, and for no other reason:

MOVESTABLE

**Open, as at HEAD.** Most of the 43 rows of item 1 still have a made-up name of their own, `CRemovalTable_...::Remove_...` or `CRetailTree_...::Erase_...`, because the element type of the tree is not proven. 0x00C2BC60, 0x00C2BC80, 0x00C362D0 and 0x00C36D60 are constructors of classes that are known by the address of their table only.

**Not checked.** The order of functions in a linked image.

## Landing

- Queue subject: `land: 70 rows call the STLport tree functions and CModeBase::FrameUpdate by their real names (C_R2PLAIN_1)`
- Body: `Forty-three functions that erase a tree node called std::_Rb_global<bool>::_Rebalance_for_erase by made-up names, and thirteen creature modes had a base class of their own. They use the shared headers now. Seven smart-pointer constructors get retail's class table. No shared header changes.`
