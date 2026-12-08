// NCreatureMode::CModeHoverBase::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: the implicit
//   ~CModeHoverBase 0x00743D40, then operator delete when bit 0 of flags is set; returns this
// Leaf: ??_GCModeHoverBase@NCreatureMode@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008EC050, 30 bytes, thiscall, `ret 4`; vftable 0x01287D14 slot 0 (RTTI .?AVCModeHoverBase@NCreatureMode@@).
// Identity (agent BEH68, run uHB; PRIORITY beh68 / BEH67 NAME_FIXES): slot 0 of the class's retail vftable; ??_G is VC7.1's scalar deleting
//   destructor (no vector form in retail, GOTCHAS NF424). FableWin.pdb ??_GCModeHoverBase@NCreatureMode@@UAEPAXI@Z (one PDB name set, used as
//   proven, owner 2026-11-30); Ego_r lists the debug ??_ECModeHoverBase@NCreatureMode@@UAEPAXI@Z (0x00912040). Was
//   ?CModeHoverBase_scalar_deleting_destructor@@YIPAXPAUCModeHoverBase@@HI@Z (a made-up free __fastcall stand-in on a one-pointer struct).
// TU: VC7.1 emits ??_GCModeHoverBase@NCreatureMode@@UAEPAXI@Z as a pick-any COMDAT beside the vtable, only in a TU whose code stores the vptr: the
//   ctor 0x008EAC40 (now on engine/NCreatureMode_CModeHoverBase.h), included below with no code of its own (the NF467 / nf424 ctor-owned unit
//   form, as 0x00744130 / 0x0073FD80). Option S: one retail compiland (the ctor's).
#include "../src/compiled/00/8e/NCreatureModeCModeHoverBase_CModeHoverBase_008eac40.cpp"
