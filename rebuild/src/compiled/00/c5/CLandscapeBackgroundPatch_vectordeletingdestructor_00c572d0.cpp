// CSalOutput::`scalar deleting destructor' -- slot 0 of the CSalOutput vftable 0x012B8DD0: ??1CSalOutput 0x00C56E60, then _CodaFree when bit 0 of the flag is set.
// Leaf: ??_GCSalOutput@@UAEPAXI@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C572D0, 30 bytes, thiscall `ret 4`.
// Name: the compiler-generated deleting destructor in slot 0 of the CSalOutput vftable 0x012B8DD0 (its slot 4 is the CSalOutput base default
//   ?CreateReverbBuffer@CSalOutput@@UAE_NI@Z 0x00C572C0, shared by the six CSalOutput-family vftables). GameCODA SDK 2.10 SalOutputDs.obj has
//   ??_GCSalOutput@@UAEPAXI@Z as 31 bytes with the destructor expanded; retail calls it out of line. Was the stand-in free function
//   ?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z (no self_symbols line at HEAD).
// A compiler-generated member has no source of its own: it is produced by a translation unit that stores the CSalOutput vftable, the
//   constructor ??0CSalOutputDs's (0x00C572F0, whose retail neighbours these are), included below. The opt-in
//   FABLE_RETAIL_CSALOUTPUTKS_OUTPUT_DTOR_DECL_ONLY (engine/CSalOutputKS.h; that unit defines it too) leaves ~CSalOutput declared, as retail's call shows.
#define FABLE_RETAIL_CSALOUTPUTKS_OUTPUT_DTOR_DECL_ONLY
#include "../src/compiled/00/c5/CGroupA00c3ec80_CGroupA00c3ec80_00c572f0.cpp"
