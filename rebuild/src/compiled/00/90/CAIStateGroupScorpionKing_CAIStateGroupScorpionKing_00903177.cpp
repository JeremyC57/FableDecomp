// CAIStateGroup_ScorpionKing::CAIStateGroup_ScorpionKing() -- the CAIStateGroupBase constructor, the vtable, then the arena-centre pointer, the empty trap-thing vector and the enemy pointer
// Leaf: ??0CAIStateGroup_ScorpionKing@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00903177, 63 bytes (packed state-group factory TU), thiscall, `ret`.
// Identity (proven): it stores vtable 0x0128D5B0 (rtti-vtables.tsv: CAIStateGroup_ScorpionKing) after the CAIStateGroupBase
//   constructor 0x008FD255, and its one reference is the factory Alloc at 0x00903424 (`push 40h ; call new ; jmp 0x00903177`);
//   Ego_r.pdb ??0CAIStateGroup_ScorpionKing@@QAE@XZ; members PArenaCentre (CIntelligentPointer<CThing>, +0x14), TrapThings
//   (vector<CIntelligentPointer<CThing> >, +0x1C), bIsRangeAttack +0x28, ChargeCount +0x2C, PEnemy
//   (CIntelligentPointer<CThingCreatureBase>, +0x30), EnemyKnockDownFrame +0x38, HealthAtLastTailStrike +0x3C: retail size
//   0x40 (Ego_r 0x44 minus 4 for the STLport vector) = the Alloc's `push 40h`.
// Label correction: the catalog's "CAIStateGroup_Guildmaster::CAIStateGroup_Guildmaster" is wrong (Guildmaster has no vector
//   at +0x1C and stores another vtable).
// Callees: CAIStateGroupBase::CAIStateGroupBase() 0x008FD255, CBaseIntelligentPointer::CBaseIntelligentPointer() 0x00A01B10
//   (twice); vtables CIntelligentPointer<CThing> 0x01238C6C and CIntelligentPointer<CThingCreatureBase> 0x0123E7D8.
// Class (account C, 2026-12-26): the default constructor is compiler-generated in Ego_r.pdb and FableWin.pdb. The object of CAIStateGroup_ScorpionKing::Alloc 0x00903424 writes it, together with
//   the class table, so this row includes that file and has no code of its own.
#include "../src/compiled/00/90/CAIStateGroupScorpionKing_Alloc_00903424.cpp"
