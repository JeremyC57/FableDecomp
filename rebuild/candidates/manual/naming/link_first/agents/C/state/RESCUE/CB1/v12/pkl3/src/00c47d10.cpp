// CAmbientTriggerList::CAmbientTriggerList(PKCTRAllocator* allocator) -- hands the base the address of the container at +8, then builds it
// Leaf: ??0CAmbientTriggerList@@QAE@PAUPKCTRAllocator@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C47D10, 79 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Stores the table 0x012B7F88. Class: libpk/CAmbientTriggerLists.h.
// Naming (kit R1_LIST_CLASSES, 2026-12-24): the self was ??0CVtable_012b7f88@@QAE@PAX@Z.
// The unit also emits the destructor 0x00C47D60, the deleting destructor 0x00C47E50 and, of the keyed list below it (table 0x012B7EF8), the destructor 0x00C47820 and the deleting destructor 0x00C47AB0: they are Option S thin rows of it.
#include "libpk/CAmbientTriggerLists.h"

namespace {
// Fidelity: scaffolding, not retail: makes this object emit the class's table and its inline functions out of line. File-local; never called.
void EmitCAmbientTriggerList()
{
    CAmbientTriggerList list(0);
}
}
