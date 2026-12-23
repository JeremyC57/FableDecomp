// CSubEventName::RemoveSuffix() -- cuts the last five characters (the `_SUBn` suffix) off a name longer than five characters by writing a NUL at length - 5
// Leaf: ?RemoveSuffix@CSubEventName@@QAEXXZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2ED20, 39 bytes, thiscall. Descriptive name (libpk/CSubEventName.h); was StripSubAnimationSuffix. No direct caller is left in the image:
//   AddSubEvent 0x00C2E960 holds the same steps expanded.
// Callees: CString::SafeStrlen @ 0x00C0BCC0 (static __stdcall, called twice), CString::SetAt @ 0x00C0C970.
// Shape: `this` kept in esi; the signed `> 5` gives `jle`.
// TU: Option S, one file with 0x00C2E8D0, which holds the body; this row adds no code. Likely one source file, not proven (libpk has no PDB).
#include "../src/compiled/00/c2/CBankProcessor_AddEvent_00c2e8d0.cpp"
