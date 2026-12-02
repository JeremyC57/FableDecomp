// CCarryingDef::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: the out-of-line
//   ~CCarryingDef 0x004DFE94, then operator delete when bit 0 of flags is set; returns this
// Leaf: ??_GCCarryingDef@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DFE78, thiscall, `ret 4`; vftable 0x01241194 slot 0 (RTTI .?AVCCarryingDef@@).
// Name (wfh5 F-WH4-DEFS-5): Ego_d carved ??_G (one PDB set); FableWin.pdb ??_E, the vftable slot spelling. Was a stand-in calling the stand-in destructor spelling ?CCarryingDef_Destruct@@YIXPAX@Z; now the
//   member VC7.1 emits for the shared header class (engine/CCarryingDef.h under FABLE_RETAIL_CCARRYINGDEF_VIRTUAL_DECLS), calling ??1CCarryingDef@@UAE@XZ (the self of 0x004DFE94).
// TU: VC7.1 emits ??_GCCarryingDef@@UAEPAXI@Z as a pick-any COMDAT beside the vtable, only in a TU whose code stores the vptr.
//   0x004DD8FF ??0CCarryingDef@@QAE@XZ stores vftable 0x01241194, so this function is produced by that translation unit,
//   included below with no code of its own (the nf251 0x00B2AB10 / Option S thin-row pattern, NF422 ctor-owned units).
#include "../src/compiled/00/4d/CCarryingDef_CCarryingDef_004dd8ff.cpp"
