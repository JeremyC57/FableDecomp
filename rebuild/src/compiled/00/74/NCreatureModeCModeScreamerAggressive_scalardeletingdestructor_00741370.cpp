// NCreatureMode::CModeScreamerAggressive::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: the PDB
//   ~CModeScreamerAggressive 0x00741390, then operator delete when bit 0 of flags is set; returns this
// Leaf: ??_GCModeScreamerAggressive@NCreatureMode@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00741370, 30 bytes, thiscall, `ret 4`; vftable 0x012681EC slot 0 (rebuild/manifest/rtti-vtables.tsv; RTTI .?AVCModeScreamerAggressive@NCreatureMode@@).
// Identity: slot 0 of the class's retail vftable; ??_G is VC7.1's scalar deleting destructor (no vector form in retail, GOTCHAS NF424).
//   Ego_d (egod_carved_names.tsv) lists ??_GCModeScreamerAggressive@NCreatureMode@@UAEPAXI@Z (one PDB name set, used as proven, owner 2026-11-30).
//   Was ?CModeScreamerAggressive_scalar_deleting_destructor@@YIPAXPAUCModeScreamerAggressive@@HI@Z (a made-up free __fastcall stand-in).
// TU: VC7.1 emits ??_GCModeScreamerAggressive@NCreatureMode@@UAEPAXI@Z as a pick-any COMDAT beside the vtable, only in a TU whose code stores the vptr: the
//   ??1 row 0x00741390 (it defines the class's constructor to emit the vtable), included below with no code of its own (the 0x008E3700
//   precedent, NF467 / nf424 ctor-owned unit form). Option S: one retail compiland.
#include "../src/compiled/00/74/NCreatureModeCModeScreamerAggressive_CModeScreamerAggressive_00741390.cpp"
