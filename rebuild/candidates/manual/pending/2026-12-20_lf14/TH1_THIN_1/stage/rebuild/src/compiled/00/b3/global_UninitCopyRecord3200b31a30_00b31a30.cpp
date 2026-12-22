// _global::UninitCopy_Record32_00b31a30(const SRecord32* first, const SRecord32* last, SRecord32* result, const __false_type&) -- placement copy-construct [first, last) of 0x20-byte records into raw storage, return the advanced result
// Leaf: ??$__uninitialized_copy@PAUCDebugScriptElement@CEngineCamera@@PAU12@@std@@YIPAUCDebugScriptElement@CEngineCamera@@PAU12@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B31A30, length 87 bytes (`ret 8`).
// Identity: catalog `_Move<CTCCameraPointScriptedSpline::CKeyCamera*>` is propagated (placement copy, 0x20 stride; CKeyCamera
//   is 0x38). The element is a descriptive 0x20-byte record. Caller: the vector insert/resize 0x00B31B10 (two calls).
// TU: VC7.1 emits ??$__uninitialized_copy@PAUCDebugScriptElement@CEngineCamera@@PAU12@@std@@YIPAUCDebugScriptElement@CEngineCamera@@PAU12@00ABU__false_type@0@@Z as a pick-any COMDAT in the landed row 0x00B31B10 (STLvector_Minsertoverflow_00b31b10.cpp), whose unit
//   compiles the function from an in-class or header-inline body; no row is edited for it. Included below with no code of
//   its own (the Option S thin home, EXTRA_RULES 2026-12-19 night; the 0x004FB310 precedent). Option S: one retail compiland.
#include "../src/compiled/00/b3/STLvector_Minsertoverflow_00b31b10.cpp"
