// CFlagOverride::`scalar deleting destructor'(unsigned int) -- ~CFlagOverride 0x00C147D0, then operator delete when bit 0 is set
// Leaf: ??_GCFlagOverride@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2C6E0.
// Identity (agentNFB12 2026-12-08, run pkdtor, for acctB_b12b16): slot 2 of vtable 0x012B4630 (??_7CFlagOverride@@6B@); the body calls 0x00C147D0. libpk: no PDB set covers it (checked Ego_r, FableWin,
//   Ego_d); the names follow the shared libpk/CEventScript.h classes and the bound vtables. Was ?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z.
// TU: a pick-any COMDAT of the translation unit of 0x00C2C6B0 CFlagOverride::CFlagOverride (its vptr store emits the vtable and this deleting destructor), included below with no code of its own
//   (the nf251 0x00B2AB10 / 0x00BBBBA0 thin-row pattern).
#include "../src/compiled/00/c2/CFlagOverride_CFlagOverride_00c2c6b0.cpp"
