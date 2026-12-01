// CHitLocationsDef::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: the out-of-line
//   ~CHitLocationsDef 0x00453BC4, then operator delete when bit 0 of flags is set; returns this
// Leaf: ??_GCHitLocationsDef@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00453BA8, 28 bytes, thiscall, `ret 4`; vftable 0x01232CB4 slot 0 (RTTI .?AVCHitLocationsDef@@).
// Name (wfn3 F-B1-4): FableWin.pdb ??_GCHitLocationsDef@@UAEPAXI@Z (one PDB); Ego_d carved names ??_ECHitLocationsDef@@UAEPAXI@Z, the
//   vftable slot spelling. Was ?scalar_deleting_destructor@CHitLocationsDef@@QAEPAXI@Z on a row-local class, calling the stand-in
//   ?CHitLocationsDef_dtor@@YIXPAVCHitLocationsDef@@@Z; now it calls ??1CHitLocationsDef@@UAE@XZ (the self of 0x00453BC4).
// TU: VC7.1 emits ??_GCHitLocationsDef@@UAEPAXI@Z as a pick-any COMDAT beside the vtable, only in a TU whose code stores the vptr.
//   0x0045264E ??0CHitLocationsDef@@QAE@XZ stores vftable 0x01232CB4, so this function is produced by that translation unit, included
//   below with no code of its own (the nf251 0x00B2AB10 / Option S thin-row pattern, NF422 ctor-owned units).
#include "../src/compiled/00/45/CHitLocationsDef_CHitLocationsDef_0045264e.cpp"
