// CTurncoatDef::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: the out-of-line
//   ~CTurncoatDef 0x004E0FCE, then operator delete when bit 0 of flags is set; returns this
// Leaf: ??_GCTurncoatDef@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E0FB2, 28 bytes, thiscall, `ret 4`; vftable 0x0124193C slot 0 (RTTI .?AVCTurncoatDef@@).
// Name (wfh5 F-WN3A-1; draft wfn3 F-B1-4): Ego_r.pdb + FableWin.pdb ??_G; Ego_d carved ??_E, the vftable slot spelling. Was a stand-in calling a stand-in destructor spelling; now the
//   member VC7.1 emits for the shared header class (engine/CTurncoatDef.h under FABLE_RETAIL_CTURNCOATDEF_VIRTUAL_DECLS), calling ??1CTurncoatDef@@UAE@XZ (the self of 0x004E0FCE).
// TU: VC7.1 emits ??_GCTurncoatDef@@UAEPAXI@Z as a pick-any COMDAT beside the vtable, only in a TU whose code stores the vptr.
//   0x004DEBA3 ??0CTurncoatDef@@QAE@XZ stores vftable 0x0124193C, so this function is produced by that translation unit,
//   included below with no code of its own (the nf251 0x00B2AB10 / Option S thin-row pattern, NF422 ctor-owned units).
#include "../src/compiled/00/4d/CTurncoatDef_CTurncoatDef_004deba3.cpp"
