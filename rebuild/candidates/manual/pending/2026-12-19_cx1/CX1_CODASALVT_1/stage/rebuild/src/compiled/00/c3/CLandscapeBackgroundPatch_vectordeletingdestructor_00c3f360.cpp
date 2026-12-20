// CSalPlatform::`scalar deleting destructor'(unsigned int) -- slot 0 of the CSalPlatform vftable 0x012B5BC0: call ~CSalPlatform 0x00C3F380,
//   then, for flag 1, the class operator delete (CodaFree 0x00C3C370), `ret 4`
// Leaf: ??_GCSalPlatform@@UAEPAXI@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3F360, 30 bytes + int3 padding.
// Names (CX1 CX1_CODASALVT_1): GameCODA 2.10 SDK, one source (descriptive_names line): CODAApi.lib SalPlatform.obj ??_GCSalPlatform@@UAEPAXI@Z,
//   pick-any (43 bytes there, with the destructor inlined; native calls the destructor's out-of-line copy). Was the stand-in free
//   function ?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z calling
//   ?CLandscapeBackgroundPatch_dtor_00c3f380@@YIXPAVCLandscapeBackgroundPatch@@@Z.
// Option S include row: the destructor unit 0x00C3F380 emits the vftable and with it this deleting destructor as a pick-any COMDAT whose
//   bytes and relocations equal retail's here (??1CSalPlatform + _CodaFree); it is included below with no code of its own.
#include "../src/compiled/00/c3/CScriptDefinitionManager_CScriptDefinitionManager_00c3f380.cpp"
