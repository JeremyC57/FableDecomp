// CCreatureModeDef::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: the out-of-line
//   ~CCreatureModeDef 0x004E0B7D, then operator delete when bit 0 of flags is set; returns this
// Leaf: ??_GCCreatureModeDef@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E0B61, thiscall, `ret 4`; vftable 0x01241704 slot 0 (RTTI .?AVCCreatureModeDef@@).
// Name (wfh5 F-WH4-DEFS-5): Ego_d carved ??_G (one PDB set); Ego_r.pdb + FableWin.pdb ??_E, the vftable slot spelling. Was a stand-in calling the stand-in destructor spelling ?CCreatureModeDef_Destruct@@YIXPAX@Z; now the
//   member VC7.1 emits for the shared header class (engine/CCreatureModeDef.h under FABLE_RETAIL_CCREATUREMODEDEF_VIRTUAL_DECLS), calling ??1CCreatureModeDef@@UAE@XZ (the self of 0x004E0B7D).
// TU: VC7.1 emits ??_GCCreatureModeDef@@UAEPAXI@Z as a pick-any COMDAT beside the vtable, only in a TU whose code stores the vptr.
//   0x004DE7DC ??0CCreatureModeDef@@QAE@XZ stores vftable 0x01241704, so this function is produced by that translation unit,
//   included below with no code of its own (the nf251 0x00B2AB10 / Option S thin-row pattern, NF422 ctor-owned units).
#include "../src/compiled/00/4d/CCreatureModeDef_CCreatureModeDef_004de7dc.cpp"
