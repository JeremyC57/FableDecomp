TITLE='NROWS landed rows call the functions of the STLport tree and of CModeBase by their real names'
PROBLEM='Callers had made-up names for functions that are landed under their right names, so a link left the reference open. 0x0042A34E had four of them, among them `Helper_0042a34e` and `_Unlink_0042a34e`.'
ITEMS=['**43 rows erase a tree node.** They call 0x0042A34E, `std::_Rb_global<bool>::_Rebalance_for_erase`, by the declaration in stlport/fable_map.h. 0x00783240 and 0x0079E580 also take the tree itself from there; they call `_M_find` 0x00782E90, and `find` and `insert_unique` of `set<CThing*>`.',
'**13 `FrameUpdate` functions of creature modes** call the base function `CTCCreatureModeManager::CModeBase::FrameUpdate`. Each had a class `CModeBase` of its own; now they use engine/CTCCreatureModeManager.h.',
'**Seven constructors of `CIntelligentPointer<T>` use engine/CIntelligentPointer.h.** The class table of each object names the deleting destructor in slot 0 now, as the table of Fable.exe does. COPYLINE']
DIRECTION='No old name is in a PDB where the new one is not.'
SIGS='None has a PDB name of the same function and class with another signature.'
OPEN='Most of the 43 rows of item 1 still have a made-up name of their own, `CRemovalTable_...::Remove_...` or `CRetailTree_...::Erase_...`, because the element type of the tree is not proven. 0x00C2BC60, 0x00C2BC80, 0x00C362D0 and 0x00C36D60 are constructors of classes that are known by the address of their table only.'
SUBJECT='NROWS rows call the STLport tree functions and CModeBase::FrameUpdate by their real names'
BODY='Forty-three functions that erase a tree node called std::_Rb_global<bool>::_Rebalance_for_erase by made-up names, and thirteen creature modes had a base class of their own. They use the shared headers now. Seven smart-pointer constructors get retail\'s class table. No shared header changes.'
