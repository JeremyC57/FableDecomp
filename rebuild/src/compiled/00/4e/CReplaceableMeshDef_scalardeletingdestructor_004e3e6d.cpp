// CReplaceableMeshDef::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: the out-of-line
//   ~CReplaceableMeshDef 0x004E3E89, then operator delete when bit 0 of flags is set; returns this
// Leaf: ??_GCReplaceableMeshDef@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E3E6D, 28 bytes, thiscall, `ret 4`; vftable 0x012430BC slot 0 (RTTI .?AVCReplaceableMeshDef@@).
// Name (wfh5 F-WN3A-1; draft wfn3 F-B1-4): FableWin.pdb ??_G (one PDB); Ego_r.pdb ??_E, the vftable slot spelling. Was a stand-in calling a stand-in destructor spelling; now the
//   member VC7.1 emits for the shared header class (engine/CReplaceableMeshDef.h under FABLE_RETAIL_CREPLACEABLEMESHDEF_VIRTUAL_DECLS), calling ??1CReplaceableMeshDef@@UAE@XZ (the self of 0x004E3E89).
// TU: VC7.1 emits ??_GCReplaceableMeshDef@@UAEPAXI@Z as a pick-any COMDAT beside the vtable, only in a TU whose code stores the vptr.
//   0x004E3E4C ??0CReplaceableMeshDef@@QAE@XZ stores vftable 0x012430BC, so this function is produced by that translation unit,
//   included below with no code of its own (the nf251 0x00B2AB10 / Option S thin-row pattern, NF422 ctor-owned units).
#include "../src/compiled/00/4e/CReplaceableMeshDef_CReplaceableMeshDef_004e3e4c.cpp"
