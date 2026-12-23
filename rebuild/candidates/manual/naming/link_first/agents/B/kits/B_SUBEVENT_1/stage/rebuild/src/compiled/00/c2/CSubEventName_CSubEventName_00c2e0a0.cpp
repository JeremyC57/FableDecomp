// CSubEventName::CSubEventName(const CString& name) -- copies the string (CString's copy constructor 0x00C0DAB0)
// Leaf: ??0CSubEventName@@QAE@ABVCString@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2E0A0, 19 bytes, `ret 4`. No caller: both users of the class hold it expanded. Likely this class, not proven: it is the first function of the
//   bank processor's run and the only 19-byte copy of this body in the image that calls 0x00C0DAB0. Descriptive class name (libpk/CSubEventName.h).
// TU: Option S, one file with 0x00C2E8D0, which holds the body; this row adds no code. Likely one source file, not proven (libpk has no PDB).
#include "../src/compiled/00/c2/CBankProcessor_AddEvent_00c2e8d0.cpp"
