// CAIStateGroupBehaviourBase::~CAIStateGroupBehaviourBase() -- destroys the pointer member at +0x14 (call 0x00A01C10), then jumps to ~CAIStateGroupBase 0x008FD288
// Leaf: ??1CAIStateGroupBehaviourBase@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008FE006, 19 bytes. Callers: the deleting destructors 0x009009CE (CAIStateGroupBehaviourBase) and 0x0090284D (CAIStateGroup_MinionBehaviourSad).
// Identity: Ego_r.pdb and FableWin.pdb mark the destructor as compiler-generated, so the class declares none.
// Unit (account C, 2026-12-26): the file of CAIStateGroup_MinionBehaviourSad::Alloc 0x00902E25, whose object writes this function (no code of its own).
#include "../src/compiled/00/90/CAIStateGroupMinionBehaviourSad_Alloc_00902e25.cpp"
