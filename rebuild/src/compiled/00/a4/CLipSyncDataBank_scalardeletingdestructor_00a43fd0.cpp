// CLipSyncDataBank::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: ~CLipSyncDataBank, then operator
//   delete when bit 0 of flags is set; returns this
// Leaf: ??_GCLipSyncDataBank@@UAEPAXI@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A43FD0, 30 bytes, thiscall, `ret 4`; vftable 0x0129D3D4 slot 0.
// Identity (NF424, S2 G2): retail RTTI .?AV of the vftable plus the FableWin / Ego_r name sets (round-1 histogram).
//   Was ?CLipSyncDataBank_scalar_deleting_destructor@@YIPAXPAVCLipSyncDataBank@@HI@Z.
// TU: VC7.1 emits ??_GCLipSyncDataBank@@UAEPAXI@Z as a pick-any COMDAT beside the vtable, only in a TU whose code stores the vptr. 0x00A42CE0
//   ??1CLipSyncDataBank@@UAE@XZ stores vftable 0x0129D3D4, so this function is produced by that translation unit, included below with no code of its own
//   (the nf251 0x00B2AB10 / Option S thin-row pattern, NF422 ctor-owned units).
// C32X s3ai: /Gr follows the included 0x00A42CE0 TU, whose STLport helper calls are __fastcall under /Gr.
#include "../src/compiled/00/a4/CLipSyncDataBank_CLipSyncDataBank_00a42ce0.cpp"
