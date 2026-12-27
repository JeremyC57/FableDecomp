// CCachedBufferList::CCachedBufferList(PKCTRAllocator* allocator) -- hands the base the address of the container at +8, then builds it
// Leaf: ??0CCachedBufferList@@QAE@PAUPKCTRAllocator@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C25500, 79 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Stores the table 0x012B3BA8. Class: libpk/CSoundEventLists.h.
// Naming (kit R1_LIST_CLASSES, 2026-12-24): the self was ??0CVtable_012b3ba8@@QAE@PAX@Z.
// The unit also emits the destructor 0x00C249E0, the deleting destructor 0x00C24C40 and, of the keyed list below it (table 0x012B3DA8), the destructor 0x00C22EE0 and the deleting destructor 0x00C25150: they are Option S thin rows of it.
#include "libpk/CSoundEventLists.h"

namespace {
// Fidelity: scaffolding, not retail: makes this object emit the class's table and its inline functions out of line. File-local; never called.
void EmitCCachedBufferList()
{
    CCachedBufferList list(0);
}
}
