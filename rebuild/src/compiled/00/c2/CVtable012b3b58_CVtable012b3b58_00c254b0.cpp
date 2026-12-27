// CPlaybackPriorityList::CPlaybackPriorityList(PKCTRAllocator* allocator) -- hands the base the address of the container at +8, then builds it
// Leaf: ??0CPlaybackPriorityList@@QAE@PAUPKCTRAllocator@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C254B0, 79 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Stores the table 0x012B3B58. Class: libpk/CSoundEventLists.h.
// Naming (kit R1_LIST_CLASSES, 2026-12-24): the self was ??0CVtable_012b3b58@@QAE@PAX@Z.
// The unit also emits the destructor 0x00C247E0, the deleting destructor 0x00C24C20 and, of the keyed list below it (table 0x012B3D60), the destructor 0x00C22ED0 and the deleting destructor 0x00C25110: they are Option S thin rows of it.
#include "libpk/CSoundEventLists.h"

namespace {
// Fidelity: scaffolding, not retail: makes this object emit the class's table and its inline functions out of line. File-local; never called.
void EmitCPlaybackPriorityList()
{
    CPlaybackPriorityList list(0);
}
}
