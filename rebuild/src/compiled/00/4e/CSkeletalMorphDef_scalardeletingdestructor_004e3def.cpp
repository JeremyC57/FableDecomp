// CSkeletalMorphDef::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: the out-of-line
//   ~CSkeletalMorphDef 0x004E3E0B, then operator delete when bit 0 of flags is set; returns this
// Leaf: ??_GCSkeletalMorphDef@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E3DEF, thiscall, `ret 4`; vftable 0x012429EC slot 0 (RTTI .?AVCSkeletalMorphDef@@).
// Name (wfh5 F-WH4-DEFS-5): FableWin.pdb ??_G (one PDB set); Ego_d carved ??_E, the vftable slot spelling. Was a stand-in calling the stand-in destructor spelling ?CSkeletalMorphDef_Destruct@@YIXPAX@Z; now the
//   member VC7.1 emits for the shared header class (engine/CSkeletalMorphDef.h under FABLE_RETAIL_CSKELETALMORPHDEF_VIRTUAL_DECLS), calling ??1CSkeletalMorphDef@@UAE@XZ (the self of 0x004E3E0B).
// TU: VC7.1 emits ??_GCSkeletalMorphDef@@UAEPAXI@Z as a pick-any COMDAT beside the vtable, only in a TU whose code stores the vptr.
//   0x004E2895 ??0CSkeletalMorphDef@@QAE@XZ stores vftable 0x012429EC, so this function is produced by that translation unit,
//   included below with no code of its own (the nf251 0x00B2AB10 / Option S thin-row pattern, NF422 ctor-owned units).
#include "../src/compiled/00/4e/CSkeletalMorphDef_CSkeletalMorphDef_004e2895.cpp"
