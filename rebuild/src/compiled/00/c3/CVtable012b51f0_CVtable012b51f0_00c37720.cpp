// CResourceWorldList::CResourceWorldList(PKCTRAllocator* allocator) -- hands the base the address of the container at +8, then builds it
// Leaf: ??0CResourceWorldList@@QAE@PAUPKCTRAllocator@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C37720, 79 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Stores the table 0x012B51F0. Class: libpk/CResourceLists.h.
// Naming (kit C_PKTABLES_3, 2026-12-25): the self was ??0CVtable_012b51f0@@QAE@PAX@Z.
// The unit also emits the destructor 0x00C37470, the deleting destructor 0x00C376C0 and, of the list class below it (table 0x012B5238), the destructor 0x00C37460 and the deleting destructor 0x00C37700: they are Option S thin rows of it.
#include "libpk/CResourceLists.h"

namespace {
// Fidelity: scaffolding, not retail: makes this object emit the class's table and its inline functions out of line. File-local; never called.
void EmitCResourceWorldList()
{
    CResourceWorldList list(0);
}
}
