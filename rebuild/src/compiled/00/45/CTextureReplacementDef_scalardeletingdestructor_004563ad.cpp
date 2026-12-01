// CTextureReplacementDef::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: the out-of-line
//   ~CTextureReplacementDef 0x004563C9, then operator delete when bit 0 of flags is set; returns this
// Leaf: ??_GCTextureReplacementDef@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004563AD, 28 bytes, thiscall, `ret 4`; vftable 0x01233074 slot 0 (RTTI .?AVCTextureReplacementDef@@).
// Name (wfh5 F-WN3A-1; draft wfn3 F-B1-4): Ego_d carved ??_G (one PDB); FableWin.pdb ??_E, the vftable slot spelling. Was a stand-in calling a stand-in destructor spelling; now the
//   member VC7.1 emits for the shared header class (engine/CTextureReplacementDef.h under FABLE_RETAIL_CTEXTUREREPLACEMENTDEF_VIRTUAL_DECLS), calling ??1CTextureReplacementDef@@UAE@XZ (the self of 0x004563C9).
// TU: VC7.1 emits ??_GCTextureReplacementDef@@UAEPAXI@Z as a pick-any COMDAT beside the vtable, only in a TU whose code stores the vptr.
//   0x00454673 ??0CTextureReplacementDef@@QAE@XZ stores vftable 0x01233074, so this function is produced by that translation unit,
//   included below with no code of its own (the nf251 0x00B2AB10 / Option S thin-row pattern, NF422 ctor-owned units).
#include "../src/compiled/00/45/CTextureReplacementDef_CTextureReplacementDef_00454673.cpp"
