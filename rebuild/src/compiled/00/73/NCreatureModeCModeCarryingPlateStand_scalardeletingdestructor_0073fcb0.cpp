// NCreatureMode::CModeCarryingPlateStand::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: the implicit
//   ~CModeCarryingPlateStand (the Filter member's ~CAnimFilterOfGroup 0x00739DB0, then ~CModeStandBase 0x0073D860), then operator delete when bit 0 of
//   flags is set; returns this
// Leaf: ??_GCModeCarryingPlateStand@NCreatureMode@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0073FCB0, 40 bytes, thiscall, `ret 4`; vftable 0x01267AA0 slot 0 (RTTI .?AVCModeCarryingPlateStand@NCreatureMode@@).
// Identity (agent BEH66, run uPS; re-gated by agent BEH67, run uPC): slot 0 of the class's retail vftable; ??_G is VC7.1's scalar deleting destructor (no vector form in retail, GOTCHAS NF424).
//   Ego_d (egod_carved_names.tsv) lists ??_GCModeCarryingPlateStand@NCreatureMode@@UAEPAXI@Z (one PDB name set, used as proven, owner 2026-11-30); FableWin.pdb
//   lists the debug ??_E / ??1 (tc_creature_mode_manager.obj 194 / 195, beside the ctor 187). Was ?CModeCarryingPlateStand_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z
//   (a made-up free __fastcall stand-in).
// TU: VC7.1 emits ??_GCModeCarryingPlateStand@NCreatureMode@@UAEPAXI@Z as a pick-any COMDAT beside the vtable, only in a TU whose code stores the vptr: the
//   ctor 0x0073FC10, included below with no code of its own (the NF467 / nf424 ctor-owned unit form, as its twin 0x0073FD80). Option S: one retail compiland
//   (FableWin tc_creature_mode_manager.obj).
#include "../src/compiled/00/73/CModeCarryingPlateStand_CModeCarryingPlateStand_0073fc10.cpp"
