// Flags: /EHsc
// IsSubEventName(const CString& name) -- true when the name is longer than five characters and its last five start with "_SUB" (the `_SUBn` suffix of a sub-event name)
// Leaf: ?IsSubEventName@@YI_NABVCString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2ECD0, 77 bytes, `ret` with the string in ecx. Descriptive name (no PDB covers
//   this library), as both callers spell it; was IsSubAnimationName. Callers: AddEvent 0x00C2E8D0 and AddSubEvent
//   0x00C2E960, which build a library CString temporary (0x00C0DAB0) and test the bool in al.
// Callee: MSVCR71 strncmp (IAT 0x01440138); "_SUB" @ 0x012B48AC. strlen is the intrinsic (inline scan), evaluated
//   twice as retail does (no CSE across the two calls).
// Shape: `__fastcall` with the string by reference in ecx; `strlen > 5` is unsigned (`jbe`); the literal is strncmp's
//   FIRST argument (pushed last); strncmp is the dllimport (call through the IAT); the result is a bool.
// TU (strong-copy rows, 2026-12-22): Option S, one compiland with 0x00C2E8D0, whose file holds the body; this row adds no code. Likely one source file, not proven (libpk has no
//   PDB): same library run, and AddEvent only matches when the compiler has seen this body.
#include "../src/compiled/00/c2/CBankProcessor_AddEvent_00c2e8d0.cpp"
