// CAmbientChannelList::CAmbientChannelList(PKCTRAllocator* allocator) -- hands the base the address of the container at +8, then builds it
// Leaf: ??0CAmbientChannelList@@QAE@PAUPKCTRAllocator@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C47DB0, 79 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Stores the table 0x012B7FD0. Class: libpk/CAmbientTriggerLists.h.
// Naming (kit C_PKTABLES_3, 2026-12-25): the self was ??0CVtable_012b7fd0@@QAE@PAX@Z.
// The unit also emits the destructor 0x00C47E00, the deleting destructor 0x00C47E70 and, of the list class below it (table 0x012B7F40), the destructor 0x00C478D0 and the deleting destructor 0x00C47CF0: they are Option S thin rows of it.
#include "libpk/CAmbientTriggerLists.h"

namespace {
// Fidelity: scaffolding, not retail: makes this object emit the class's table and its inline functions out of line. File-local; never called.
void EmitCAmbientChannelList()
{
    CAmbientChannelList list(0);
}
}
