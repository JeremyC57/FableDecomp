// CCreatureGeneratorDef::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: the out-of-line
//   ~CCreatureGeneratorDef 0x004E0545, then operator delete when bit 0 of flags is set; returns this
// Leaf: ??_GCCreatureGeneratorDef@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E0529, 28 bytes, thiscall, `ret 4`; vftable 0x01241384 slot 0 (RTTI .?AVCCreatureGeneratorDef@@).
// Name (wfh5 F-WN3A-1; draft wfn3 F-B1-4): Ego_d carved ??_G (one PDB); Ego_r.pdb + FableWin.pdb ??_E, the vftable slot spelling. Was a stand-in calling a stand-in destructor spelling; now the
//   member VC7.1 emits for the shared header class (engine/CCreatureGeneratorDef.h under FABLE_RETAIL_CCREATUREGENERATORDEF_VIRTUAL_DECLS), calling ??1CCreatureGeneratorDef@@UAE@XZ (the self of 0x004E0545).
// TU: VC7.1 emits ??_GCCreatureGeneratorDef@@UAEPAXI@Z as a pick-any COMDAT beside the vtable, only in a TU whose code stores the vptr.
//   0x004DE1DF ??0CCreatureGeneratorDef@@QAE@XZ stores vftable 0x01241384, so this function is produced by that translation unit,
//   included below with no code of its own (the nf251 0x00B2AB10 / Option S thin-row pattern, NF422 ctor-owned units).
#include "../src/compiled/00/4d/CCreatureGeneratorDef_CCreatureGeneratorDef_004de1df.cpp"
