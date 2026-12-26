// CSampleIndexList::CSampleIndexList(PKCTRAllocator* allocator) -- hands the base the address of the container at +8, then builds it
// Leaf: ??0CSampleIndexList@@QAE@PAUPKCTRAllocator@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3B580, 79 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Stores the table 0x012B5650. Class: libpk/CIndexNodeLists.h.
// Naming (kit R1_LIST_CLASSES, 2026-12-24): the self was ??0CVtable_012b5650@@QAE@PAX@Z.
// The unit also emits the destructor 0x00C3B5D0, the deleting destructor 0x00C3B620 and, of the keyed list below it (table 0x012B5608), the destructor 0x00C3B370 and the deleting destructor 0x00C3B560: they are Option S thin rows of it.
#include "libpk/CIndexNodeLists.h"

namespace {
// Fidelity: scaffolding, not retail: makes this object emit the class's table and its inline functions out of line. File-local; never called.
void EmitCSampleIndexList()
{
    CSampleIndexList list(0);
}
}
