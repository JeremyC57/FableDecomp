// CAIStateGroup_VersusScorpionKing::CAIStateGroup_VersusScorpionKing() -- construct the state group: base CAIStateGroup_VersusEnemyBase, own vtable, the PArenaCentreThing tracked pointer
// Leaf: ??0CAIStateGroup_VersusScorpionKing@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0090143E, 36 bytes, thiscall, `ret`; a size-optimised TU packed without padding (the
//   previous function, the VersusEnemyBase ??_G 0x00901422, ends with `ret 4` at 0x0090143B), so the unaligned start is real.
// Identity (proven): stores the CAIStateGroup_VersusScorpionKing vtable 0x0128CBE4 (RTTI .?AVCAIStateGroup_VersusScorpionKing@@;
//   slot 0 is its ??_G 0x00901466 right after this body); the member vtable 0x01238C6C is .?AV?$CIntelligentPointer@VCThing@@@@,
//   at +0x1D = Ego_r.pdb CAIStateGroup_VersusScorpionKing::PArenaCentreThing (offset 29, CIntelligentPointer<CThing>); the only
//   caller is the factory 0x00902BA2 (`new` of 0x28 bytes = the PDB size 40, then a tail jmp here). Ego_r.pdb name set
//   ??0CAIStateGroup_VersusScorpionKing@@QAE@XZ (donor 0x0091DBE4, right after ??0CAIStateGroup_VersusEnemyBase@@QAE@XZ 0x0091DBC1,
//   as retail places 0x009013FA / 0x0090143E). The catalog label "CAIStateGroupBehaviourBase::CAIStateGroupBehaviourBase" is wrong.
// Callees: CAIStateGroup_VersusEnemyBase::CAIStateGroup_VersusEnemyBase 0x009013FA (landed), CBaseIntelligentPointer::
//   CBaseIntelligentPointer 0x00A01B10.
// Layout: Ego_r.pdb CAIStateGroup_VersusEnemyBase (0x1C: CAIStateGroupBase 0x14 + CIntelligentPointer<CThingCreatureBase>
//   PTargetThing +0x14, vtable 0x0123E7D8) + bool GoClockwise +0x1C + CIntelligentPointer<CThing> PArenaCentreThing +0x1D
//   (0x28 bytes): the tracked pointer type is 1-aligned, the class keeps 4-byte alignment (PDB size 40, not 37).
// Class (account C, 2026-12-26): the default constructor is compiler-generated in Ego_r.pdb and FableWin.pdb. The object of CAIStateGroup_VersusScorpionKing::Alloc 0x00902BA2 writes it, together with
//   the class table, so this row includes that file and has no code of its own.
#include "../src/compiled/00/90/CAIStateGroupVersusScorpionKing_Alloc_00902ba2.cpp"
