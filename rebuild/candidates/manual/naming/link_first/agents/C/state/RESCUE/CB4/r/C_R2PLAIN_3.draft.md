# C_R2PLAIN_3: 57 landed rows take the names of STLport and of the PDBs

Account C kit (builder CB4), built from the edits of reader R2 (sheet R2_PLAIN_3). Built at BASESHA. Gated at GATEDSHA. No shared header changes.

**Problem.** Rows and their callers had stand-in names, such as `SElement8`, `list_T_009c6ec0` and `CRetailAllocator_24`. Callers and homes used different names for one address, so a link left the reference open.

**Not a plain rename.** In these rows more than the spelling of a name changes:

1. **0x0041E61B is the free function `ShowErrorMessage(ERRORMESSAGE_TYPE)`**, as both PDBs have it. The name at HEAD made it a member of `NUISystem::CManager`.

2. **0x00881860 is `CScreenEffectPriorityStack::DeleteDisplacementEntry(void*, float)`**, public in both PDBs. Its landed caller 0x006B8390 has another wrong name of its own and is not in this kit.

3. **Two list destructors and their bases**: 0x009C6EC0 and 0x009C7020 for `list<CCountedPointer<const CFileInstaller::CFileInfo> >`, 0x00A0A840 and 0x00A0A880 for `list<CMeshBankManager::CMeshDataBankInfo>`. The first of each pair is `~_List_base`, the second `~list`.

4. **Eight rows are STLport's heap and sort functions**: 0x0088C7C0, 0x0088CE60, 0x009267A0, 0x00927B60, 0x005F7D85, 0x005FA0C3, 0x00680460 and the allocator 0x0057EFF0. 0x0088C7C0 and 0x0088CE60 sort `CAIStateGroupBase*` with `CKeyPairCompareGreater`.

5. **0x0045DEE9 `TransferMap` keeps its one parameter.** The function ends in `ret 4` and reads one argument.

6. **0x005806DF `vector<CHeroMarriageInfo>::reserve`** has the allocator argument in its name now, as in both PDBs (Ego_r.pdb 0x005738AC, FableWin.pdb 0x01E7101E) and as its landed caller 0x0057E2F1 calls it. The row calls `_M_allocate_and_copy` 0x0057F8A7 by the name of its home.

7. **34 rows use more shared headers**, with switches that exist already, in place of declarations of their own:

| Headers | Rows |
|---|---|
| stlport/fable_containers.h | 10: 0x007DD1C0 0x005FD0F0 0x0063EB20 0x00B3A850 0x00B3A8C0 0x0045DE67 0x0045F178 0x0065FE9A 0x006E79E0 0x00680950 |
| engine/CIntelligentPointer.h, stlport/fable_containers.h | 4: 0x006DDA20 0x00B0F790 0x00B0F810 0x00771030 |
| engine/CAIStateGroupBase.h | 4: 0x009445F0 0x00944D10 0x00961550 0x00944690 |
| engine/CIntelligentPointer.h, engine/CVectorMap.h, stlport/fable_containers.h | 2: 0x009267A0 0x00927B60 |
| engine/CFileInstaller.h, stlport/fable_containers.h | 2: 0x009C6EC0 0x009C7020 |
| engine/CMeshBankManager.h, engine/CMeshDataBank.h | 2: 0x00A0A840 0x00A0A880 |
| engine/CCountedPointer.h | 2: 0x004DBE1D 0x00AC3960 |
| stlport/fable_containers.h, stlport/fable_map.h | 2: 0x004E281F 0x006AA100 |
| engine/CD3DFormatInfo.h | 1: 0x009BE530 |
| engine/CChunkedFileSuperChunk.h, engine/CCountedPointer.h | 1: 0x00ABFCD0 |
| engine/CVectorMap.h, stlport/fable_containers.h | 1: 0x005F7D85 |
| engine/CHeroMarriageInfo.h | 1: 0x0057EFF0 |
| engine/CCountedPointer.h, engine/CDisplayManager.h, engine/CMainGameComponent.h, engine/CSystemManager.h, engine/CTCInGameMenu.h, engine/CTCInventory.h, engine/CThing.h, engine/CUserProfileManager.h, engine/ETCInterfaceType.h, engine/NGameText_CDataBank.h, engine/NUISystem_CAction.h, engine/NUISystem_CActionParamEBOOL.h, engine/NUISystem_CActionParamSLONG.h, engine/NUISystem_CActionParamULONG.h, engine/NUISystem_CComponent.h, engine/NUISystem_CManager.h, engine/NUISystem_CRedefinerList.h, engine/NUISystem_CSlider.h, engine/NUISystem_CText.h, engine/NUISystem_CTextSlider.h, engine/NUISystem_CUIState.h, engine/NUISystem_CViewport.h, stlport/fable_containers.h, stlport/fable_map.h | 1: 0x0053CA7B |
| engine/CNavigatorBase.h | 1: 0x00A19B20 |

**Direction of the names.** Every changed own name, callee and data name was compared with the name sets of Ego_r.pdb, FableWin.pdb and Ego_d.pdb. No old name is in a PDB where the new one is not.

**Signatures.** Every name that stands in no PDB name set was compared with the PDB names of the same function and class. One differs: `CPersistContext::TransferMap` 0x0045DEE9 has one parameter in Fable.exe (item 5). The PDB builds pass the name of the field, and a default value, too.

**Rows (57)**


**Own functions.** All 57 rows are byte-equal to Fable.exe, with the same callees.

**Checks before the gate.** Kit applied at PREBASE: STEPS
Class tables, gate step 6: STEP6. Behaviour tests, `logs/kit_tests.log`: TESTLINE.

**Predicted tracker moves.** `EXPECTED_MOVES.tsv` was predicted before the build. Lines that the pre-check showed to be wrong were corrected for the cause in this table, and for no other reason:

MOVESTABLE

**Open, as at HEAD.** Sixteen rows keep a wrong name of their own; the kit changes only names that they call. They are the deleting destructors 0x007DD1C0, 0x004E281F, 0x00771030, 0x00A19B20 and 0x00AC3960, the list destructors 0x00B0F790, 0x00B0F810, 0x00B3A850 and 0x00B3A8C0, the state-group members 0x009445F0, 0x00944D10 and 0x00944690, the slot-34 function 0x006A9D10, and 0x006773F0, 0x007B5740 and 0x00ABFCD0. 0x006B8390, the landed caller of 0x00881860, has the wrong own name `_Cons_val_pair_ulong_CAnimationEntry`.

**Not checked.** The order of functions in a linked image.

## Landing

- Queue subject: `land: 57 heap, sort and list rows take their STLport and PDB names (C_R2PLAIN_3)`
- Body: `Heap, sort and list functions had stand-in names, and callers used other names than the homes. They take the STLport 4.6 names with their element types, or the names of the PDBs. No shared header changes.`
