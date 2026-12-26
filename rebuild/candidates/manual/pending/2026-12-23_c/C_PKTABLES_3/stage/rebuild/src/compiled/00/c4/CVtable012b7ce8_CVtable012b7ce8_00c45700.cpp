// CAmbientSoundList::CAmbientSoundList(PKCTRAllocator* allocator) -- hands the base the address of the container at +8, then builds it
// Leaf: ??0CAmbientSoundList@@QAE@PAUPKCTRAllocator@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C45700, 79 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Stores the table 0x012B7CE8. Class: libpk/CResourceLists.h.
// Naming (kit C_PKTABLES_3, 2026-12-25): the self was ??0CVtable_012b7ce8@@QAE@PAX@Z.
// The unit also emits the destructor 0x00C45750, the deleting destructor 0x00C457C0 and, of the list class below it (table 0x012B7C58), the destructor 0x00C452C0 and the deleting destructor 0x00C45640: they are Option S thin rows of it.
#include "libpk/CResourceLists.h"

namespace {
// Fidelity: scaffolding, not retail: makes this object emit the class's table and its inline functions out of line. File-local; never called.
void EmitCAmbientSoundList()
{
    CAmbientSoundList list(0);
}
}
