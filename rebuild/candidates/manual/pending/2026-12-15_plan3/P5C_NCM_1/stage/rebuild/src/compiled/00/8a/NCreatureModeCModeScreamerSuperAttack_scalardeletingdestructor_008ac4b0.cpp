// NCreatureMode::CModeScreamerSuperAttack::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: the PDB
//   ~CModeScreamerSuperAttack 0x008AC4D0, then operator delete when bit 0 of flags is set; returns this
// Leaf: ??_GCModeScreamerSuperAttack@NCreatureMode@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008AC4B0, 30 bytes, thiscall, `ret 4`; vftable 0x01278338 slot 0 (rebuild/manifest/rtti-vtables.tsv; RTTI .?AVCModeScreamerSuperAttack@NCreatureMode@@).
// Identity: slot 0 of the class's retail vftable; ??_G is VC7.1's scalar deleting destructor (no vector form in retail, GOTCHAS NF424).
//   Ego_d (egod_carved_names.tsv) lists ??_GCModeScreamerSuperAttack@NCreatureMode@@UAEPAXI@Z (one PDB name set, used as proven, owner 2026-11-30).
//   Was ?CModeScreamerSuperAttack_scalar_deleting_destructor@@YIPAXPAUCModeScreamerSuperAttack@@HI@Z (a made-up free __fastcall stand-in).
// TU: VC7.1 emits ??_GCModeScreamerSuperAttack@NCreatureMode@@UAEPAXI@Z as a pick-any COMDAT beside the vtable, only in a TU whose code stores the vptr: the
//   constructor row 0x008AC3F0, included below with no code of its own (the 0x008E3700
//   precedent, NF467 / nf424 ctor-owned unit form). Option S: one retail compiland.
#include "../src/compiled/00/8a/NCreatureModeCModeScreamerSuperAttack_CModeScreamerSuperAttack_008ac3f0.cpp"
