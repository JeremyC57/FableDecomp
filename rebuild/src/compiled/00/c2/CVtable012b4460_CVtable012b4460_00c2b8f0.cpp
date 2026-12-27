// CGridCursorList::CGridCursorList(PKCTRAllocator* allocator) -- hands the base the address of the container at +8, then builds it
// Leaf: ??0CGridCursorList@@QAE@PAUPKCTRAllocator@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2B8F0, 79 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Stores the table 0x012B4460. Class: libpk/CGridCursorList.h.
// Naming (kit C_PKTABLES_3, 2026-12-25): the self was ??0CVtable_012b4460@@QAE@PAX@Z.
// The unit also emits the destructor 0x00C2B940, the deleting destructor 0x00C2BA80 and, of the keyed list below it (table 0x012B4340), the destructor 0x00C2B170 and the deleting destructor 0x00C2B810: they are Option S thin rows of it.
#include "libpk/CGridCursorList.h"

namespace {
// Fidelity: scaffolding, not retail: makes this object emit the class's table and its inline functions out of line. File-local; never called.
void EmitCGridCursorList()
{
    CGridCursorList list(0);
}
}
