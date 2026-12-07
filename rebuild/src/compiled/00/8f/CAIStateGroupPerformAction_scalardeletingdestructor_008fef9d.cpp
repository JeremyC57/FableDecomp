// CAIStateGroup_PerformAction::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: the implicit
//   ~CAIStateGroup_PerformAction (which ends in ~CAIStateGroupBase 0x008FD288), then operator delete when bit 0 of flags is set; returns this
// Leaf: ??_GCAIStateGroup_PerformAction@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008FEF9D, 28 bytes, thiscall, `ret 4`; vftable 0x0128B398 slot 0.
// Identity (agent BEH63, the PerformAction unit): slot 0 of retail vftable 0x0128B398 (RTTI .?AVCAIStateGroup_PerformAction@@); FableWin.pdb
//   ??_GCAIStateGroup_PerformAction@@UAEPAXI@Z (one PDB) and ??1CAIStateGroup_PerformAction@@UAE@XZ (inlined here). Was
//   ?CAIStateGroup_PerformAction_ScalarDeletingDestructor@@YIPAXPAXHI@Z (a made-up free __fastcall stand-in).
// TU: VC7.1 emits it as a pick-any COMDAT beside the vtable in a TU whose code stores the vptr: the ctor 0x008FEF8B, included below with no code of
//   its own (the NF467 / nf424 ctor-owned unit form); that TU is size-optimised, as retail's `pop ecx` needs.
#include "../src/compiled/00/8f/CAIStateGroupPerformAction_CAIStateGroupPerformAction_008fef8b.cpp"
