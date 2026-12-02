// CKrakenDef::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: the out-of-line
//   ~CKrakenDef 0x004E13DF, then operator delete when bit 0 of flags is set; returns this
// Leaf: ??_GCKrakenDef@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E13C3, thiscall, `ret 4`; vftable 0x01241B2C slot 0 (RTTI .?AVCKrakenDef@@).
// Name (wfh5 F-WH4-DEFS-5): FableWin.pdb ??_G (one PDB set); Ego_r.pdb ??_E, the vftable slot spelling. Was a stand-in calling the stand-in destructor spelling ?CKrakenDef_Destruct@@YIXPAX@Z; now the
//   member VC7.1 emits for the shared header class (engine/CKrakenDef.h under FABLE_RETAIL_CKRAKENDEF_IMPLICIT_DTOR), calling ??1CKrakenDef@@UAE@XZ (the self of 0x004E13DF).
// TU: VC7.1 emits ??_GCKrakenDef@@UAEPAXI@Z as a pick-any COMDAT beside the vtable, only in a TU whose code stores the vptr.
//   0x004DEF86 ??0CKrakenDef@@QAE@XZ stores vftable 0x01241B2C, so this function is produced by that translation unit,
//   included below with no code of its own (the nf251 0x00B2AB10 / Option S thin-row pattern, NF422 ctor-owned units).
#include "../src/compiled/00/4d/CKrakenDef_CKrakenDef_004def86.cpp"
