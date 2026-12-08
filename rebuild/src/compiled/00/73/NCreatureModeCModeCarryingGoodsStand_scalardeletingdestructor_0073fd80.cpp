// NCreatureMode::CModeCarryingGoodsStand::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: the implicit
//   ~CModeCarryingGoodsStand (the Filter member's ~CAnimFilterOfGroup 0x00739DB0, then ~CModeStandBase 0x0073D860), then operator delete when bit 0 of
//   flags is set; returns this
// Leaf: ??_GCModeCarryingGoodsStand@NCreatureMode@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0073FD80, 40 bytes, thiscall, `ret 4`; vftable 0x01267AE8 slot 0 (RTTI .?AVCModeCarryingGoodsStand@NCreatureMode@@).
// Identity (agent BEH64, run uCG): slot 0 of the class's retail vftable; ??_G is VC7.1's scalar deleting destructor (no vector form in retail, GOTCHAS NF424).
//   Ego_d (egod_carved_names.tsv) lists ??_GCModeCarryingGoodsStand@NCreatureMode@@UAEPAXI@Z; FableWin.pdb lists ??_E / ??1 of the class (one PDB name set
//   for the ??_G spelling, used as proven, owner 2026-11-30). Was ?CModeCarryingGoodsStand_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z (a made-up free
//   __fastcall stand-in).
// TU: VC7.1 emits ??_GCModeCarryingGoodsStand@NCreatureMode@@UAEPAXI@Z as a pick-any COMDAT beside the vtable, only in a TU whose code stores the vptr: the
//   ctor 0x0073FCE0, included below with no code of its own (the NF467 / nf424 ctor-owned unit form; the PerformAction unit 0x008FEA25 precedent).
#include "../src/compiled/00/73/CModeCarryingGoodsStand_CModeCarryingGoodsStand_0073fce0.cpp"
