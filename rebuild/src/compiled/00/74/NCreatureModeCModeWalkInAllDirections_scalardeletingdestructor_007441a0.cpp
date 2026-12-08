// NCreatureMode::CModeWalkInAllDirections::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: the implicit
//   ~CModeWalkInAllDirections (the Filter member's inline ~CAnimFilterNoGroup: CAnimFilterBase's vptr 0x0122FFCC at +0x40, then ~CModeHoverBase
//   0x00743D40), then operator delete when bit 0 of flags is set; returns this
// Leaf: ??_GCModeWalkInAllDirections@NCreatureMode@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007441A0, 37 bytes, thiscall, `ret 4`; vftable 0x012687AC slot 0 (RTTI .?AVCModeWalkInAllDirections@NCreatureMode@@).
// Identity (agent BEH67, run uHV; PRIORITY beh67 Hover chain): slot 0 of the class's retail vftable; Ego_r.pdb 0x00756DE0 + FableWin.pdb 0x024C0980
//   ??_GCModeWalkInAllDirections@NCreatureMode@@UAEPAXI@Z (FableWin tc_creature_mode_manager.obj, beside the Alloc 0x024C07D0 and the ctor 0x024C0860).
//   Was ??_GCFilteredEventContainer_007441a0@@QAEPAXI@Z (a made-up class with a row-local model and a Kill_007441a0 emitter).
// TU: VC7.1 emits ??_GCModeWalkInAllDirections@NCreatureMode@@UAEPAXI@Z as a pick-any COMDAT beside the vtable, only in a TU whose code stores the vptr:
//   the Alloc 0x00744160 (its inline ctor stores it), included below with no code of its own (the NF467 / nf424 owner-row unit form, as 0x00900DC2 on
//   0x00900D9E). Option S: one retail compiland (FableWin tc_creature_mode_manager.obj).
#include "../src/compiled/00/74/NCreatureModeCModeWalkInAllDirections_Alloc_00744160.cpp"
