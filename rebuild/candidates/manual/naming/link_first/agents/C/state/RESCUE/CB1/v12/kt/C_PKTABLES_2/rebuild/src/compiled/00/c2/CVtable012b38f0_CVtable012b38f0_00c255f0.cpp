// CLoadingBufferList::CLoadingBufferList(PKCTRAllocator* allocator) -- hands the base the address of the container at +8, then builds it
// Leaf: ??0CLoadingBufferList@@QAE@PAUPKCTRAllocator@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C255F0, 79 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Stores the table 0x012B38F0. Class: libpk/CSoundEventLists.h.
// Naming (kit R1_LIST_CLASSES, 2026-12-24): the self was ??0CVtable_012b38f0@@QAE@PAX@Z.
// The unit also emits the destructor 0x00C23280, the deleting destructor 0x00C23510 and, of the list class below it (table 0x012B3E80), the destructor 0x00C227F0 and the deleting destructor 0x00C25210: they are Option S thin rows of it.
#include "libpk/CSoundEventLists.h"

namespace {
// Fidelity: scaffolding, not retail: makes this object emit the class's table and its inline functions out of line. File-local; never called.
void EmitCLoadingBufferList()
{
    CLoadingBufferList list(0);
}
}
