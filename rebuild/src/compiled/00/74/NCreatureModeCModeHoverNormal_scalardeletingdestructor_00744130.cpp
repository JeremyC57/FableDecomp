// NCreatureMode::CModeHoverNormal::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: the implicit
//   ~CModeHoverNormal (the Filter member's ~CAnimFilterOfGroup 0x00739DB0, then ~CModeHoverBase 0x00743D40), then operator delete when bit 0 of flags
//   is set; returns this
// Leaf: ??_GCModeHoverNormal@NCreatureMode@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00744130, 40 bytes, thiscall, `ret 4`; vftable 0x012687FC slot 0 (RTTI .?AVCModeHoverNormal@NCreatureMode@@).
// Identity (agent BEH67, run uHV; PRIORITY beh67 Hover chain): slot 0 of the class's retail vftable; ??_G is VC7.1's scalar deleting destructor (no
//   vector form in retail, GOTCHAS NF424). FableWin.pdb ??_GCModeHoverNormal@NCreatureMode@@UAEPAXI@Z (0x024C0680, tc_creature_mode_manager.obj, beside
//   the ctor 0x024C04B0 and ??1CModeHoverBase 0x024C06C0; one PDB name set, used as proven, owner 2026-11-30); Ego_r lists the debug ??_E (0x00756D80).
//   Was ?CModeHoverNormal_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z (a made-up free __fastcall stand-in).
// TU: VC7.1 emits ??_GCModeHoverNormal@NCreatureMode@@UAEPAXI@Z as a pick-any COMDAT beside the vtable, only in a TU whose code stores the vptr: the
//   ctor 0x00744040, included below with no code of its own (the NF467 / nf424 ctor-owned unit form, as 0x0073FD80 / 0x008E3700). Option S: one
//   retail compiland (FableWin tc_creature_mode_manager.obj).
#include "../src/compiled/00/74/CModeHoverNormal_CModeHoverNormal_00744040.cpp"
