// CSubEventName::IsSubEvent() const -- true when the name is longer than five characters and its last five start with "_SUB" (the `_SUBn` suffix of a sub-event name)
// Leaf: ?IsSubEvent@CSubEventName@@QBE_NXZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2ECD0, 77 bytes, thiscall, bool in al. Descriptive name (libpk/CSubEventName.h); was IsSubAnimationName. Callers: AddEvent 0x00C2E8D0 and
//   AddSubEvent 0x00C2E960.
// Callee: MSVCR71 strncmp (IAT 0x01440138); "_SUB" @ 0x012B48AC. strlen is the intrinsic (inline scan), evaluated twice as retail does.
// Shape: `strlen > 5` is unsigned (`jbe`); the literal is strncmp's FIRST argument (pushed last); strncmp is the dllimport (call through the IAT).
// TU: Option S, one file with 0x00C2E8D0, which holds the body; this row adds no code. Likely one source file, not proven (libpk has no PDB).
#include "../src/compiled/00/c2/CBankProcessor_AddEvent_00c2e8d0.cpp"
