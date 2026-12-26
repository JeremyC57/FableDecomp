// CDriverIndexList::CDriverIndexList(PKCTRAllocator* allocator) -- hands the base the address of the container at +8, then builds it
// Leaf: ??0CDriverIndexList@@QAE@PAUPKCTRAllocator@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3AFF0, 79 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Stores the table 0x012B5578. Class: libpk/CIndexNodeLists.h.
// Naming (kit C_PKTABLES_3, 2026-12-25): the self was ??0CVtable_012b5578@@QAE@PAX@Z.
// The unit also emits the destructor 0x00C3B040, the deleting destructor 0x00C3B090 and, of the keyed list below it (table 0x012B5530), the destructor 0x00C3ADE0 and the deleting destructor 0x00C3AFD0: they are Option S thin rows of it.
#include "libpk/CIndexNodeLists.h"

namespace {
// Fidelity: scaffolding, not retail: makes this object emit the class's table and its inline functions out of line. File-local; never called.
void EmitCDriverIndexList()
{
    CDriverIndexList list(0);
}
}
