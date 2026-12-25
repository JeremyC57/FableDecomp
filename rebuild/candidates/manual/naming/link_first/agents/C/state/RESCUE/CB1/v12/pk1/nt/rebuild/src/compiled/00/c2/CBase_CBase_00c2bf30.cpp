// CEmitterCreateEntryVisitor::~CEmitterCreateEntryVisitor() -- implicit destructor of a class without members to release: only the table of the base class 0x012B44A8 is stored
// Leaf: ??1CEmitterCreateEntryVisitor@@UAE@XZ
// Flags: /EHsc
// Naming (kit C_PKTABLES_1, 2026-12-25): the self was ??1T@@QAE@XZ.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2BF30, 7 bytes. The deleting destructor in slot 1 of the class table 0x012B44B8 calls it, and the unwind code of the function that has the visitor as a local.
// Thin row: the file of 0x00C2BCF0, included below, holds the constructor 0x00C2BC60 and emits this destructor with the class table; no code of its own.
#include "../src/compiled/00/c2/CDispatcherB00c2c7e0_Register_00c2bcf0.cpp"
