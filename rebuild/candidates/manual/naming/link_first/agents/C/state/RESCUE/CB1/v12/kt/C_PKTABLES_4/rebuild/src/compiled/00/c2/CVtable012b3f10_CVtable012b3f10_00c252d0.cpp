// CSoundControlList::CSoundControlList(PKCTRAllocator* allocator) -- hands the base the address of the container at +8, then builds it
// Leaf: ??0CSoundControlList@@QAE@PAUPKCTRAllocator@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C252D0, 79 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Stores the table 0x012B3F10. Class: libpk/CSoundEventLists.h.
// Naming (kit R1_LIST_CLASSES, 2026-12-24): the self was ??0CVtable_012b3f10@@QAE@PAX@Z.
// The unit also emits the destructor 0x00C25320, the deleting destructor 0x00C25660 and, of the keyed list below it (table 0x012B3C40), the destructor 0x00C243C0 and the deleting destructor 0x00C24F00: they are Option S thin rows of it.
#include "libpk/CSoundEventLists.h"

namespace {
// Fidelity: scaffolding, not retail: makes this object emit the class's table and its inline functions out of line. File-local; never called.
void EmitCSoundControlList()
{
    CSoundControlList list(0);
}
}
