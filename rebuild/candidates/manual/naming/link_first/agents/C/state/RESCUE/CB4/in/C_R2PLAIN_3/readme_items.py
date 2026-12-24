TITLE='NROWS landed rows take the names of STLport and of the PDBs'
PROBLEM='Rows and their callers had stand-in names, such as `SElement8`, `list_T_009c6ec0` and `CRetailAllocator_24`. Callers and homes used different names for one address, so a link left the reference open.'
ITEMS=['**0x0041E61B is the free function `ShowErrorMessage(ERRORMESSAGE_TYPE)`**, as both PDBs have it. The name at HEAD made it a member of `NUISystem::CManager`.',
'**0x00881860 is `CScreenEffectPriorityStack::DeleteDisplacementEntry(void*, float)`**, public in both PDBs. Its landed caller 0x006B8390 has another wrong name of its own and is not in this kit.',
'**Two list destructors and their bases**: 0x009C6EC0 and 0x009C7020 for `list<CCountedPointer<const CFileInstaller::CFileInfo> >`, 0x00A0A840 and 0x00A0A880 for `list<CMeshBankManager::CMeshDataBankInfo>`. The first of each pair is `~_List_base`, the second `~list`.',
'**Eight rows are STLport\'s heap and sort functions**: 0x0088C7C0, 0x0088CE60, 0x009267A0, 0x00927B60, 0x005F7D85, 0x005FA0C3, 0x00680460 and the allocator 0x0057EFF0. 0x0088C7C0 and 0x0088CE60 sort `CAIStateGroupBase*` with `CKeyPairCompareGreater`.',
'**0x0045DEE9 `TransferMap` keeps its one parameter.** The function ends in `ret 4` and reads one argument.']
DIRECTION='No old name is in a PDB where the new one is not.'
SIGS='One differs: `CPersistContext::TransferMap` 0x0045DEE9 has one parameter in Fable.exe (item 5). The PDB builds pass the name of the field, and a default value, too.'
OPEN='Sixteen rows keep a wrong name of their own; the kit changes only names that they call. They are the deleting destructors 0x007DD1C0, 0x004E281F, 0x00771030, 0x00A19B20 and 0x00AC3960, the list destructors 0x00B0F790, 0x00B0F810, 0x00B3A850 and 0x00B3A8C0, the state-group members 0x009445F0, 0x00944D10 and 0x00944690, the slot-34 function 0x006A9D10, and 0x006773F0, 0x007B5740 and 0x00ABFCD0. 0x006B8390, the landed caller of 0x00881860, has the wrong own name `_Cons_val_pair_ulong_CAnimationEntry`.'
SUBJECT='NROWS heap, sort and list rows take their STLport and PDB names'
BODY='Heap, sort and list functions had stand-in names, and callers used other names than the homes. They take the STLport 4.6 names with their element types, or the names of the PDBs. No shared header changes.'

ITEMS.append('**0x005806DF `vector<CHeroMarriageInfo>::reserve`** has the allocator argument in its name now, as in both PDBs (Ego_r.pdb 0x005738AC, FableWin.pdb 0x01E7101E) and as its landed caller 0x0057E2F1 calls it. The row calls `_M_allocate_and_copy` 0x0057F8A7 by the name of its home.')
