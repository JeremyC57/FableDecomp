// CFishingDef::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: the out-of-line
//   ~CFishingDef 0x004E0DEB, then operator delete when bit 0 of flags is set; returns this
// Leaf: ??_GCFishingDef@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E0DCF, 28 bytes, thiscall, `ret 4`; vftable 0x012418C4 slot 0 (RTTI .?AVCFishingDef@@).
// Name (wfh5 F-WN3A-1; draft wfn3 F-B1-4): FableWin.pdb ??_G (one PDB); Ego_d carved ??_E, the vftable slot spelling. Was a stand-in calling a stand-in destructor spelling; now the
//   member VC7.1 emits for the shared header class (engine/CFishingDef.h under FABLE_RETAIL_CFISHINGDEF_VIRTUAL_DECLS), calling ??1CFishingDef@@UAE@XZ (the self of 0x004E0DEB).
// TU: VC7.1 emits ??_GCFishingDef@@UAEPAXI@Z as a pick-any COMDAT beside the vtable, only in a TU whose code stores the vptr.
//   0x004DE8F5 ??0CFishingDef@@QAE@XZ stores vftable 0x012418C4, so this function is produced by that translation unit,
//   included below with no code of its own (the nf251 0x00B2AB10 / Option S thin-row pattern, NF422 ctor-owned units).
#include "../src/compiled/00/4d/CFishingDef_CFishingDef_004de8f5.cpp"
