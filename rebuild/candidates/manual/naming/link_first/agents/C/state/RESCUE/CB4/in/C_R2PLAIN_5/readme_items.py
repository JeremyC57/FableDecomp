TITLE='NROWS landed rows take the names of STLport and of the PDBs'
PROBLEM='Rows and their callers had stand-in names, such as `ListPushFrontWrapper_00660553`, `CRetailVector_00a5e6a0` and `SKeyedRecord20`. Callers and homes used different names for one address, so a link left the reference open.'
ITEMS=['**0x00F334C0 is `CPersistContext_TransferableVector<CDefString>::Resize(long)`**, private virtual in the PDBs. The name at HEAD was `_Umove_EWeaponClass`.',
'**0x0059B5C2 is `NUISystem::CFrontEndManager::ProcessEvent(EEvent)`**, virtual. The name at HEAD was `Update(int)`.',
'**0x007ECE60 is `CTCCarriedActionUseBase::OnActionUseInHand(CThing&)`**. The name at HEAD was `vfunc_32`.',
'**Eleven members of `CSoundManagerLH`, the def classes and `CMap` are virtual**, as the PDBs and the class tables have them; the names at HEAD said not virtual, or were free functions. They are 0x00A3E350, 0x00A3EB60, 0x00A3EC30, 0x00A3E330, 0x00A3E380, 0x00A3EBF0, 0x0044C549, 0x0044C599, 0x0044C6AB, 0x00453178 and 0x00827870. 0x00A3EB60 and 0x00A3ECB0 use the interface class `CASoundEmitter`, 0x00A3EC30 and 0x00A3EBF0 a handle of type `unsigned long`.',
'**0x004E069F, 0x006AF790, 0x007F76E0 and 0x00BDDD10** are virtual members of `CShopItemDef`, `CTCPhysicsBase`, `CTCActivationReceptorBase` and `CLocalDetailCacheMap::CQuadTreeElement`. 0x00686AA0 is `CTCBase::Serialise(CPersistContext&, bool)`. 0x00B3B240 is private and takes a `CEngineMemoryInit`. 0x0069E870 is a protected member of `NDisplayView::CView3DBase`.',
'**Three `push_back` functions** 0x00660553, 0x006605BB and 0x00660FC9, and the `insert` 0x0065FD5E, are members of `list<...>`. At HEAD they were "push front" wrappers.',
'**Tree functions of eight maps and sets** (0x00429CFB to 0x005BB066, 0x0083B120) come from stlport/fable_map.h with the element type of the map that calls them. 0x00450774 had the name `LTextTreeWalkThrough::BuildTreeArray`; it is `_Rb_tree<ECombatCreatureType, ...>::_M_erase`.',
'**The two `resize` homes 0x00A5E6A0 and 0x00BAC990** get their element types from their callers 0x00A5D7C0 and 0x00BAC320, which are in the kit.']
DIRECTION='No old name is in a PDB where the new one is not.'
SIGS='Eleven differ from the PDB and stay, because the PDB builds use another STL and STLport 4.6 declares the function so: `resize(n, const T&)`, `erase` with plain pointers, `push_back(const T&)`, constructors with an allocator argument, and `CVectorMap::LowerBound`, which returns STLport\'s plain pointer.'
OPEN='0x006BAA40, 0x009AC9E0 and 0x00669DF0 keep made-up names of their own; the kit changes only names that they call.'
SUBJECT='NROWS tree, list, sound and def-class rows take their STLport and PDB names'
BODY='Heap, sort, tree, list and vector functions had stand-in names, and callers used other names than the homes. They take the STLport 4.6 names with their element types. Members of the sound manager, of def classes and of the front end take the names of the PDBs. No shared header changes.'
