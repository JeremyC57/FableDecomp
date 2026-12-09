// CSalOutputDsReverb::`scalar deleting destructor' -- slot 0 of the vftable 0x012B8D98: ??1CSalOutputDsReverb 0x00C56D60, then _CodaFree when bit 0 is set.
// Leaf: ??_GCSalOutputDsReverb@@UAEPAXI@Z
// Flags: /Ob1
// /Ob1 (NFB36 run ob1, D-NFB35-5): the CSalOutputDsReverb unit's flag (row 0x00C56D60 carries it). The leaf is the same 30 bytes with and
//   without it (the included constructor unit leaves the destructor declared); the row now compiles the included unit under the unit's flag.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C56E40, 30 bytes, thiscall `ret 4`.
// Name: the compiler-generated deleting destructor in slot 0 of ??_7CSalOutputDsReverb@@6B@. GameCODA SDK 2.10 SalOutputDsReverb.obj has
//   ??_GCSalOutputDsReverb@@UAEPAXI@Z as 36 bytes with the empty destructor expanded (1 structural difference); retail calls it out of line. Was the stand-in
//   free function ?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z (no self_symbols line at HEAD).
// A compiler-generated member has no source of its own: retail's out-of-line call means the unit that emitted it did not define the destructor, so it is the
//   constructor's (0x00C56D30), included below (the destructor's own unit expands the destructor here: 36 bytes, the SDK's form).
#include "../src/compiled/00/c5/C3DAnimationUtil_C3DAnimationUtil_00c56d30.cpp"
