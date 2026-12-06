// CCombatAction_ControlledStrafeJump::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: the implicit
//   ~CCombatAction_ControlledStrafeJump (only ~CCombatActionBase 0x0062E900: the C3DVector / bool members have no destructor), then operator delete
//   when bit 0 of flags is set; returns this
// Leaf: ??_GCCombatAction_ControlledStrafeJump@@UAEPAXI@Z
// Identity: FableWin.pdb + Ego_d (egod_carved_names.tsv) ??_GCCombatAction_ControlledStrafeJump@@UAEPAXI@Z, slot 0 of the RTTI vftable
//   ??_7CCombatAction_ControlledStrafeJump@@6B@ 0x01276974 (labels_rtti_port placement). Was the free stand-in
//   ?CCombatAction_ControlledStrafeJump_scalar_deleting_destructor@@YIPAXPAVCCombatAction_ControlledStrafeJump@@HI@Z over a row-local model.
// Retail: Fable.exe (TLC, VC7.1) @ 0x0085C310, 30 bytes, thiscall, `ret 4`.
// Model: Option S thin row (agent DEF11, 2026-12-06, run csj): the owner 0x0085C190 (??0CCombatAction_ControlledStrafeJump, shared
//   engine/CCombatAction_ControlledStrafeJump.h VIRTUAL_MODEL + _C3DVECTOR_MEMBERS, this run) stores the vptr, so its TU emits the vftable and this
//   slot-0 ??_G as a pick-any COMDAT; no other landed object defines it (all 10 landed sources naming the class compiled, symeq.py).
#include "../src/compiled/00/85/CCombatActionControlledStrafeJump_CCombatActionControlledStrafeJump_0085c190.cpp"
