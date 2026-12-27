// CCombatSequenceGeneric::~CCombatSequenceGeneric() -- the destructor the compiler makes: releases the definition, then the base destructor
// Thin row of 0x006EC4F0: CCombatManager::FillCombatSequenceList, which creates the sequence and so makes the compiler write its class table.
// Leaf: ??1CCombatSequenceGeneric@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006F1770 (RTTI: CCombatSequenceGeneric : CCombatSequenceBase). Names: Ego_r.pdb and FableWin.pdb.
// Callee: CCombatSequenceBase::~CCombatSequenceBase 0x008B0A60 (tail jump); the definition is released through slot 1 of its class table.
#include "../src/compiled/00/6e/CCombatManager_FillCombatSequenceList_006ec4f0.cpp"
