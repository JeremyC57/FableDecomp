// `anonymous namespace'::CEventFilter_HitEventWithWeapon::operator()(NEntityEvents::CEventHitBase* event) const -- true when the hit was dealt with a live weapon whose definition index is the filter's WeaponDefIndex
// Leaf: ??RCEventFilter_HitEventWithWeapon@?A0x70a0c557@@QBE_NPAVCEventHitBase@NEntityEvents@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008D43C0, length 48 bytes, `ret 4`.
// Name: FableWin.pdb 0x02B09B10 ??RCEventFilter_HitEventWithWeapon@?A0x70a0c557@@QBE_NPAVCEventHitBase@NEntityEvents@@@Z (compare with the `?A0x`
//   hash stripped); Ego_r.pdb layout CEventFilter_HitEventWithWeapon { long WeaponDefIndex; }.
// TU: Option S, one retail compiland with 0x008D48F0, whose file holds the class (FableWin.pdb: game_script_thing.obj, the same `?A0x` hash as the
//   GetEvent instances); this row adds no code. Retail has no direct call or jump here: GetEvent 0x008D49B0 inlines the test
//   (0x008D49F8..0x008D4A13). The member is in the class (pick-any copy); it was defined outside the class (strong) in a file of its own, kept
//   by a pointer that retail does not have. The unit emits the copy without such a helper.
// Callee: NEntityEvents::CEventHitBase::GetPWeaponUsed() const @ 0x00810FD0.
// Layout: retail CThing DefGlobalIndex (unsigned short) +0x8c, Dead bit 0 of +0x91 (PDB +0x9c / +0xa1).
#include "../src/compiled/00/8d/CTCEntityEvents_GetEvent_008d48f0.cpp"
