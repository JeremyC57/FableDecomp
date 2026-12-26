// CDriverRecordList::CDriverRecordList(long mode) -- hands the base the address of the container at +8, then builds it
// Leaf: ??0CDriverRecordList@@QAE@J@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C30450, 79 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Stores the table 0x012B4B90. Class: libpk/CBankRecordLists.h.
// Naming (kit R1_LIST_CLASSES, 2026-12-24): the self was ??0CVtable_012b4b90@@QAE@PAX@Z.
// The unit also emits the destructor 0x00C30300, the deleting destructor 0x00C303C0 and, of the keyed list below it (table 0x012B4AB8), the destructor 0x00C2FBC0 and the deleting destructor 0x00C30140: they are Option S thin rows of it.
#include "libpk/CBankRecordLists.h"

namespace {
// Fidelity: scaffolding, not retail: makes this object emit the class's table and its inline functions out of line. File-local; never called.
void EmitCDriverRecordList()
{
    CDriverRecordList list(1);
}
}
