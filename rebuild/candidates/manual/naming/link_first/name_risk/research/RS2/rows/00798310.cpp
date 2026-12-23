// CTCUnholyPower scalar deleting destructor -- run ~CTCUnholyPower, free the object when bit 0 of the flags is set, return it
// Retail: Fable.exe (TLC, VC7.1) @ 0x00798310 (thiscall, flags on the stack, `ret 4`; modelled as a __fastcall free function with
//   the unused edx slot: the same register / stack shape). The compiler's ??_G / ??_E body; the self stays this free stand-in
//   (a hand-written deleting destructor cannot carry the compiler's name).
// Callee: CTCUnholyPower::~CTCUnholyPower() @ 0x00794AC0 (Ego_r.pdb / FableWin.pdb ??1CTCUnholyPower@@UAE@XZ, public virtual), called
//   non-virtually (qualified); operator delete(void*).
// wfn2 WN2A (2026-12-01): the destructor callee moved off the free stand-in ?CTCUnholyPower_dtor@@YIXPAVCTCUnholyPower@@@Z onto the
//   shared engine/CTCUnholyPower.h (opt-ins as the landed 0x00798180 HasFrameUpdate) and its PDB destructor.
// Header: engine/CTCUnholyPower.h (opt-ins as in the landed row CTCUnholyPower_HasFrameUpdate_00798180.cpp).
// Leaf: ??_GCTCUnholyPower@@UAEPAXI@Z
// Name: FableWin.pdb and the class table (was ?CTCUnholyPower_scalar_deleting_destructor@@YIPAXPAVCTCUnholyPower@@HI@Z).
// TU: written by the compiler with the class table; thin row of 0x007941D0 (Option S, the 0x004FB310 form).
#include "../src/compiled/00/79/CTCUnholyPower_CTCUnholyPower_007941d0.cpp"
