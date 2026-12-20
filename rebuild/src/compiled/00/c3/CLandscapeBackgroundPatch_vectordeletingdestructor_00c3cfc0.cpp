// CCodaSource::`scalar deleting destructor'(unsigned int) -- slot 0 of the GameCODA source vftable 0x012B5A88: call ~CCodaSource 0x00C3CF40,
//   then, for flag 1, the class operator delete (CodaFree 0x00C3C370), `ret 4`
// Leaf: ??_GCCodaSource@@UAEPAXI@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3CFC0, 30 bytes + int3 padding.
// Names (CX1 CX1_CODASRC_1): GameCODA 2.10 SDK, one source (descriptive_names line): CODAApi.lib's CodaSource.obj / CodaContext.obj /
//   Coda2DSource.obj define ??_GCCodaSource@@UAEPAXI@Z as pick-any COMDATs (there with the destructor inlined; native calls the
//   destructor's out-of-line copy). Was the stand-in free function
//   ?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z calling
//   ?CLandscapeBackgroundPatch_dtor_00c3cf40@@YIXPAVCLandscapeBackgroundPatch@@@Z.
// Option S include row (the 0x008D4720 form; coordinator one-row grant, 2026-12-20): CCodaSource is abstract (slots 5 and 8 pure), so no
//   construction scaffold can emit its vftable; the destructor unit 0x00C3CF40 emits the vftable and with it this deleting destructor as a
//   pick-any COMDAT whose bytes and relocations equal retail's here (probe: 30 bytes, 0 differences, ??1CCodaSource + _CodaFree). It is
//   included below with no code of its own.
#include "../src/compiled/00/c3/CAIStateGroupCreatureUseCoverBase_CAIStateGroupCreatureUseCoverBase_00c3cf40.cpp"
