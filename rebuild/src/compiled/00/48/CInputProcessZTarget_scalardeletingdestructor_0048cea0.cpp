// CInputProcessZTarget::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: ~CInputProcessZTarget
//   (0x0048CEC0, out of line), then operator delete when bit 0 of flags is set; returns this
// Leaf: ??_GCInputProcessZTarget@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0048CEA0, 30 bytes, thiscall, `ret 4`; vftable ??_7CInputProcessZTarget@@6B@ slot 0.
// Identity (agent DEF, 2026-12-06): retail RTTI .?AVCInputProcessZTarget@@ (Ego_d ??_7CInputProcessZTarget@@6B@ / ??_R4) and FableWin.pdb
//   ??1CInputProcessZTarget@@UAE@XZ for its callee. Was ?CInputProcessZTarget_scalar_deleting_destructor@@YIPAXPAVCInputProcessZTarget@@HI@Z,
//   a free __fastcall stand-in calling the free stand-in ?CInputProcessZTarget_dtor@@YIXPAVCInputProcessZTarget@@@Z.
// TU: VC7.1 emits ??_GCInputProcessZTarget@@UAEPAXI@Z as a pick-any COMDAT beside the vtable, only in a TU whose code stores the vptr. 0x00488D10
//   ?InitInterfaces@CPlayer@@AAEXXZ constructs CInputProcessZTarget, so this function is produced by that translation unit, included below
//   with no code of its own (the nf251 0x00B2AB10 / Option S thin-row pattern, as 0x0048B560).
#include "../src/compiled/00/48/CPlayer_InitInterfaces_00488d10.cpp"
