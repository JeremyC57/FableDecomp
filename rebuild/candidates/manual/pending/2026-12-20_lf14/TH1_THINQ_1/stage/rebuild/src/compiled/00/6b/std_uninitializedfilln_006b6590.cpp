// CIDrawEnvironmentParams::CThemeChannel * std::uninitialized_fill_n<CIDrawEnvironmentParams::CThemeChannel *, unsigned int, CIDrawEnvironmentParams::CThemeChannel>(CIDrawEnvironm... -- STLport three-argument front end: copy-construct n theme channels into raw storage, return first + n
//   Was the stand-in label: std::uninitialized_fill_n(CThemeChannel* first, unsigned int n, const CThemeChannel& x) -- STLport three-argument front end: copy-construct n theme channels into raw s...
// Leaf: ??$uninitialized_fill_n@PAUCThemeChannel@CIDrawEnvironmentParams@@IU12@@std@@YIPAUCThemeChannel@CIDrawEnvironmentParams@@PAU12@IABU12@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006B6590, 45 bytes (+ int3 padding), `ret 4`.
// Callers: one site, 0x006B6BF7 (the vector<CThemeChannel> fill/resize helper).
// Callees: CThemeChannel::CThemeChannel(const CThemeChannel&) @ 0x006B6010 (out of line; catalog
//   "CFeatDef_CopySpecializedData" is propagated -- the landed 0x006B6500 uninitialized_copy calls it as the 0x1F0-byte
//   copy constructor).
// Label correction: the catalog `_Fill_n<unsigned long*,unsigned int,unsigned long>` is propagated; the stride (0x1F0)
//   and the copy constructor name the element (NEnvironmentInternal CThemeChannel, as 0x006B6560 fill).
// TU: VC7.1 emits ??$uninitialized_fill_n@PAUCThemeChannel@CIDrawEnvironmentParams@@IU12@@std@@YIPAUCThemeChannel@CIDrawEnvironmentParams@@PAU12@IABU12@@Z as a pick-any COMDAT in the landed row 0x006B6B30 (stdvector_Mfillinsert_006b6b30.cpp), whose unit
//   compiles the function from an in-class or header-inline body; no row is edited for it. Included below with no code of
//   its own (the Option S thin home, EXTRA_RULES 2026-12-19 night; the 0x004FB310 precedent). Option S: one retail compiland.
#include "../src/compiled/00/6b/stdvector_Mfillinsert_006b6b30.cpp"
