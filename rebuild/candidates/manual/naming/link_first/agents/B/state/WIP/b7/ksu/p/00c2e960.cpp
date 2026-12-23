// CBankProcessor::AddSubEvent(const CEventRecord& record) -- when sub-events are enabled (+0x76) and the record's name ends in "_SUBn", register a copy of the record under the name with its five-character suffix cut off, as a sub-event trigger
// Leaf: ?AddSubEvent@CBankProcessor@@QAEXABUCEventRecord@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C2E960, length 208 bytes (207 + int3 padding), __fastcall, `ret 4`.
// Owner: the libpk bank processor (constructed at 0x00C2E0C0, run step by step by 0x00C2EB00, which tests the log's
//   IsOk @ 0x00C307C0 after each step): data +0x00, sound manager +0x04, log +0x08, driver map +0x0C, sample map +0x3C,
//   criteria-trigger registry +0x6C, number-trigger registry +0x70, option bytes +0x74..+0x7A. No PDB covers libpk: names are descriptive.
// Caller: 0x00C2EA93 (AddSubEvents). Callees: CString's copy constructor @ 0x00C0DAB0, operator= @ 0x00C0C0C0, SetAt @ 0x00C0C970
//   (landed), SafeStrlen @ 0x00C0BCC0 (landed, `__stdcall`), destructor @ 0x00C0BA40; CSubEventName::IsSubEvent @ 0x00C2ECD0 (same TU);
//   CEventRecord's copy constructor @ 0x00C3B710 (name, then the driver-number array copied) and destructor @ 0x00C3B6B0 (frees
//   the array, then the name); AddEventTrigger(record, subEvent) @ 0x00C2E7A0.
// Name: the catalog's `AnimationEvent_ProcessMapping` is a guess; descriptive.
// Shape: built under /EHsc. The flag test returns before edi is saved; the name copy lives in the dead argument slot (EH
//   state 0), the record copy in the frame (state 1, a byte store placed between the operator= push and call). The cut is
//   `SetAt(SafeStrlen(name) - 5, 0)`: the 0 is pushed before the length is computed.
// The cut is CSubEventName::RemoveSuffix 0x00C2ED20, expanded here. The local is destroyed in the unwinding code 0x01213C3E through 0x00C2EBA0.
// TU: Option S, one file with 0x00C2E8D0, which holds the body; this row adds no code. Likely one source file, not proven (libpk has no PDB).
#include "../src/compiled/00/c2/CBankProcessor_AddEvent_00c2e8d0.cpp"
