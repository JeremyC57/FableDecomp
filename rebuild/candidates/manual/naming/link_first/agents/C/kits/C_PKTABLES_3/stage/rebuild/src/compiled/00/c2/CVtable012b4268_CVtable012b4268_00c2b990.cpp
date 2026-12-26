// CResourceSoundList::CResourceSoundList(PKCTRAllocator* allocator) -- hands the base the address of the container at +8, then builds it
// Leaf: ??0CResourceSoundList@@QAE@PAUPKCTRAllocator@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2B990, 79 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Stores the table 0x012B4268. Class: libpk/CResourceLists.h.
// Naming (kit C_PKTABLES_3, 2026-12-25): the self was ??0CVtable_012b4268@@QAE@PAX@Z.
// The unit also emits the destructor 0x00C2B220, the deleting destructor 0x00C2B640 and, of the keyed list below it (table 0x012B4388), the destructor 0x00C2ACD0 and the deleting destructor 0x00C2B850: they are Option S thin rows of it.
#include "libpk/CResourceLists.h"

namespace {
// Fidelity: scaffolding, not retail: makes this object emit the class's table and its inline functions out of line. File-local; never called.
void EmitCResourceSoundList()
{
    CResourceSoundList list(0);
}
}
