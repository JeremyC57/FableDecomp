// CCreateEntryVisitor::CCreateEntryVisitor(CSoundEmitter* emitter) -- constructs the stack visitor CSoundEmitter::CreateEntriesForSource walks the source's items with
// Leaf: ??0CCreateEntryVisitor@@QAE@PAVCSoundEmitter@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C37BD0, 18 bytes, thiscall `ret 4`: stores vtable 0x012B528C and the emitter at +4.
// Identity (descriptive, style): libpk has no PDB or RTTI and the GameCODA SDK does not name the class. Slot 0 (0x00C379F0)
//   forwards each item to the emitter's CreateEntry 0x00C37990; named like CAllocateVisitor 0x00C36270, the same pattern.
// TU: Option S thin row. The only caller, 0x00C37C40, keeps `this` in edx across the call, so both bodies are one unit.
// Naming (kit C_PKTABLES_3): the self was ??0CVtable_012b528c@@QAE@PAX@Z.
#include "../src/compiled/00/c3/CSoundEmitter00c37c40_CreateEntriesForSource_00c37c40.cpp"
