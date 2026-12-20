// CSalContext::`scalar deleting destructor'(unsigned int) -- slot 0 of the CSalContext vftable 0x012B5B80: call ~CSalContext 0x00C3E2A0,
//   then, for flag 1, the class operator delete (CodaFree 0x00C3C370), `ret 4`
// Leaf: ??_GCSalContext@@UAEPAXI@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3E380, 30 bytes + int3 padding.
// Names (CX1 CX1_CODASALVT_1): GameCODA 2.10 SDK, one source (descriptive_names line): CODAApi.lib SalContext.obj ??_GCSalContext@@UAEPAXI@Z,
//   pick-any, 30 bytes (the same call of the out-of-line destructor copy; 0 non-relocation differences). Was the collision stand-in
//   ?VecDel@T@@QAEPAXI@Z calling ?Dtor_00c3e2a0@T@@QAEXXZ (and the no-home booking ??_GCAudioPlatform@@UAEPAXI@Z of CX1_CODALISTCD_1).
// Option S include row: the destructor unit 0x00C3E2A0 emits the vftable and with it this deleting destructor as a pick-any COMDAT whose
//   bytes and relocations equal retail's here (??1CSalContext + _CodaFree); it is included below with no code of its own.
#include "../src/compiled/00/c3/CAudioPlatform_CAudioPlatform_00c3e2a0.cpp"
