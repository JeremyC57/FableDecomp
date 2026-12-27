// CEventPriorityList::CEventPriorityList(PKCTRAllocator* allocator) -- hands the base the address of the container at +8, then builds it
// Leaf: ??0CEventPriorityList@@QAE@PAUPKCTRAllocator@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C25410, 79 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Stores the table 0x012B3AC8. Class: libpk/CSoundEventLists.h.
// Naming (kit R1_LIST_CLASSES, 2026-12-24): the self was ??0CVtable_012b3ac8@@QAE@PAX@Z.
// The unit also emits the destructor 0x00C24520, the deleting destructor 0x00C24BE0 and, of the keyed list below it (table 0x012B3CD0), the destructor 0x00C22EB0 and the deleting destructor 0x00C25090: they are Option S thin rows of it.
#include "libpk/CSoundEventLists.h"

namespace {
// Fidelity: scaffolding, not retail: makes this object emit the class's table and its inline functions out of line. File-local; never called.
void EmitCEventPriorityList()
{
    CEventPriorityList list(0);
}
}
