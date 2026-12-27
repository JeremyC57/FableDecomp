// CCombatSequenceGeneric::`scalar deleting destructor'(unsigned int) -- calls the destructor, then operator delete when bit 0 of the flags is set
// Thin row of 0x006EC4F0: CCombatManager::FillCombatSequenceList, which creates the sequence and so makes the compiler write its class table.
// Leaf: ??_GCCombatSequenceGeneric@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006F1750; slot 0 of the class table 0x01261D74.
// Callees: CCombatSequenceGeneric::~CCombatSequenceGeneric 0x006F1770, operator delete 0x00BFE9BC.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#include "../src/compiled/00/6e/CCombatManager_FillCombatSequenceList_006ec4f0.cpp"
