// CAmbientSourceList::CAmbientSourceList(PKCTRAllocator* allocator) -- hands the base the address of the container at +8, then builds it
// Leaf: ??0CAmbientSourceList@@QAE@PAUPKCTRAllocator@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C38260, 79 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Stores the table 0x012B5328. Class: libpk/CAmbientSourceList.h.
// Naming (kit C_PKTABLES_3, 2026-12-25): the self was ??0CVtable_012b5328@@QAE@PAX@Z.
// The unit also emits the destructor 0x00C382B0, the deleting destructor 0x00C38300 and, of the keyed list below it (table 0x012B52E0), the destructor 0x00C38060 and the deleting destructor 0x00C38240: they are Option S thin rows of it.
#include "libpk/CAmbientSourceList.h"

namespace {
// Fidelity: scaffolding, not retail: makes this object emit the class's table and its inline functions out of line. File-local; never called.
void EmitCAmbientSourceList()
{
    CAmbientSourceList list(0);
}
}
