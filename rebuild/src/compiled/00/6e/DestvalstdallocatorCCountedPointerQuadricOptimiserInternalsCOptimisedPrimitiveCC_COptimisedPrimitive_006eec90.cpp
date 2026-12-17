// CCountedPointer<CCombatSequenceBase>::~CCountedPointer() -- release one counted pointer
// Leaf: ??1?$CCountedPointer@VCCombatSequenceBase@@@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006EEC90, 53 bytes, no retail caller (the unreferenced out-of-line COMDAT copy the combat_manager TU emits).
//   Callees: the count block's DeleteFunc (indirect), operator delete 0x00BFE9BC.
//
// The shared count block's RefCount drops by one; at zero its DeleteFunc runs on the block's Data and the block is
// freed. Data and then Info are cleared (the destructor's Data-first order, engine/CCountedPointer.h: retail emits one
// ~CCountedPointer COMDAT per T). The catalog's "Release" placeholder and the earlier _Dest_val label name this body; the
// order of the two stores is the destructor's, not ReleaseData's (Info first).
// Identity (one PDB, owner rule 2026-11-30; PLAN5 D5b, round-15 ruling 2): T from FableWin.pdb's debug\combat_manager.obj module stream
//   (the module lists 1 such Ts against 3 retail placeholder copies, so the pin decides this one). This copy sits between the proven anchors 0x006EDC50 (ordinal 83, CCombatManager::RegisterCombatant) and 0x006EF290 (ordinal 1190, ??$?R$$CBVCThingCreatureBase@@@CThingCompare_Nearest@@QBEPBVCThingCreatureBase@@PBV1@0@Z);
//   that gap holds exactly this copy, and exactly one unplaced candidate ordinal lies between the two: ~CCountedPointer<CCombatSequenceBase> (ordinal 362).
//   Was a generated stand-in pointee class (EXTRA_RULES 2026-10-28).
// Matching: `this` in ecx; DeleteFunc is __fastcall (Data in ecx); the block goes back through operator delete.
#include "engine/CCountedPointer.h"
class CCombatSequenceBase;
template CCountedPointer<CCombatSequenceBase>::~CCountedPointer();
