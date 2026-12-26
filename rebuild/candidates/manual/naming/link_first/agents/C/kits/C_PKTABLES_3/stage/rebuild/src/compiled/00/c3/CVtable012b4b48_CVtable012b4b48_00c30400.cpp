// CSampleHeaderList::CSampleHeaderList(long mode) -- hands the base the address of the container at +8, then builds it
// Leaf: ??0CSampleHeaderList@@QAE@J@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C30400, 79 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Stores the table 0x012B4B48. Class: libpk/CBankRecordLists.h.
// Naming (kit C_PKTABLES_3, 2026-12-25): the self was ??0CVtable_012b4b48@@QAE@PAX@Z.
// The unit also emits the destructor 0x00C302B0, the deleting destructor 0x00C303A0 and, of the keyed list below it (table 0x012B4A70), the destructor 0x00C2F970 and the deleting destructor 0x00C2FFF0: they are Option S thin rows of it.
#include "libpk/CBankRecordLists.h"

namespace {
// Fidelity: scaffolding, not retail: makes this object emit the class's table and its inline functions out of line. File-local; never called.
void EmitCSampleHeaderList()
{
    CSampleHeaderList list(1);
}
}
