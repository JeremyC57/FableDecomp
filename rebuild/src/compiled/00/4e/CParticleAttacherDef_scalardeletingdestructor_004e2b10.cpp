// CParticleAttacherDef::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: the out-of-line
//   ~CParticleAttacherDef 0x004E2B2C, then operator delete when bit 0 of flags is set; returns this
// Leaf: ??_GCParticleAttacherDef@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E2B10, thiscall, `ret 4`; vftable 0x01242364 slot 0 (RTTI .?AVCParticleAttacherDef@@).
// Name (wfh5 F-WH4-DEFS-5): Ego_d carved ??_G (one PDB set); FableWin.pdb ??_E, the vftable slot spelling. Was a stand-in calling the stand-in destructor spelling ?CParticleAttacherDef_Destruct@@YIXPAX@Z; now the
//   member VC7.1 emits for the shared header class (engine/CParticleAttacherDef.h under FABLE_RETAIL_CPARTICLEATTACHERDEF_VIRTUAL_DECLS), calling ??1CParticleAttacherDef@@UAE@XZ (the self of 0x004E2B2C).
// TU: VC7.1 emits ??_GCParticleAttacherDef@@UAEPAXI@Z as a pick-any COMDAT beside the vtable, only in a TU whose code stores the vptr.
//   0x004E0B9C ??0CParticleAttacherDef@@QAE@XZ stores vftable 0x01242364, so this function is produced by that translation unit,
//   included below with no code of its own (the nf251 0x00B2AB10 / Option S thin-row pattern, NF422 ctor-owned units).
#include "../src/compiled/00/4e/CParticleAttacherDef_CParticleAttacherDef_004e0b9c.cpp"
