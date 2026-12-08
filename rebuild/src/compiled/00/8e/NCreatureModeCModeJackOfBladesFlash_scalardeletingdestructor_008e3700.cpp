// NCreatureMode::CModeJackOfBladesFlash::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: the implicit
//   ~CModeJackOfBladesFlash 0x008E3720, then operator delete when bit 0 of flags is set; returns this
// Leaf: ??_GCModeJackOfBladesFlash@NCreatureMode@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008E3700, 30 bytes, thiscall, `ret 4`; vftable 0x012857A8 slot 0 (RTTI .?AVCModeJackOfBladesFlash@NCreatureMode@@).
// Identity (agent BEH66, run uJB): slot 0 of the class's retail vftable; ??_G is VC7.1's scalar deleting destructor (no vector form in retail, GOTCHAS NF424).
//   Ego_d (egod_carved_names.tsv) lists ??_GCModeJackOfBladesFlash@NCreatureMode@@UAEPAXI@Z (one PDB name set, used as proven, owner 2026-11-30); Ego_r /
//   FableWin list the debug build's ??_E (FableWin 0x02849660, creature_modes.obj 143, beside the ctor 140 and ??1 144). Was
//   ?CModeJackOfBladesFlash_scalar_deleting_destructor@@YIPAXPAUCModeJackOfBladesFlash@@HI@Z (a made-up free __fastcall stand-in).
// TU: VC7.1 emits ??_GCModeJackOfBladesFlash@NCreatureMode@@UAEPAXI@Z as a pick-any COMDAT beside the vtable, only in a TU whose code stores the vptr: the
//   ctor 0x008D7E60, included below with no code of its own (the NF467 / nf424 ctor-owned unit form; the uCG 0x0073FD80 precedent). Option S: one retail
//   compiland (FableWin creature_modes.obj).
#include "../src/compiled/00/8d/NCreatureModeCModeJackOfBladesFlash_CModeJackOfBladesFlash_008d7e60.cpp"
