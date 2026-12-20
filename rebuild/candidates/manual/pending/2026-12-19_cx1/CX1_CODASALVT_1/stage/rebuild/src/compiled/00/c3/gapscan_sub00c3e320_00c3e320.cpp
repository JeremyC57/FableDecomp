// CSalContext::ReleaseBufferStream(CSalBuffer*) -- slot 1 of the CSalContext vftable 0x012B5B80 (inherited at 0x012B5BC4 by CSalPlatform): empty, `ret 4`
// Leaf: ?ReleaseBufferStream@CSalContext@@UAEXPAVCSalBuffer@@@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3E320, 3 bytes (`ret 4`) + int3 padding.
// Names (CX1 CX1_CODASALVT_1): GameCODA 2.10 SDK, one source (descriptive_names line): CODAApi.lib SalContext.obj / SalPlatform.obj ?ReleaseBufferStream@CSalContext@@UAEXPAVCSalBuffer@@@Z, pick-any, 3 bytes, slot 1 of the SDK ??_7CSalContext@@6B@. Was the collision stand-in ?Hook@T@@QAEXH@Z.
// Option S include row (CX1_CODASRC_1 slot-body form): the destructor unit 0x00C3E2A0 emits the vftable ??_7CSalContext@@6B@ and with it
//   this slot function as a pick-any COMDAT whose bytes and relocations equal retail's here; it is included below with no code of its own
//   (CATALOG_EDITS gives the row that unit's flags). Rule-3 pick-any home: every other unit that emits the vftable (0x00C4D000,
//   0x00C3E520, 0x00C3F380) emits an identical copy.
#include "../src/compiled/00/c3/CAudioPlatform_CAudioPlatform_00c3e2a0.cpp"
