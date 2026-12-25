// CEmitterDestroyEntryVisitor::~CEmitterDestroyEntryVisitor() -- implicit destructor of a class without members to release: only the table of the base class 0x012B44A8 is stored
// Leaf: ??1CEmitterDestroyEntryVisitor@@UAE@XZ
// Flags: /EHsc
// Naming (kit C_PKTABLES_1, 2026-12-25): the self was ??1T@@QAE@XZ.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2BF60, 7 bytes. The deleting destructor in slot 1 of the class table 0x012B44C0 calls it, and the unwind code of the function that has the visitor as a local.
// Thin row: the file of 0x00C2BD40, included below, holds the constructor 0x00C2BC80 and emits this destructor with the class table; no code of its own.
#include "../src/compiled/00/c2/CAgentB00c2c8f0_Handle_00c2bd40.cpp"
