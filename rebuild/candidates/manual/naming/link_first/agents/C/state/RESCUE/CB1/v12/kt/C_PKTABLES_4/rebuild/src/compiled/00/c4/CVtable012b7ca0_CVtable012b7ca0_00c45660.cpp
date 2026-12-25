// CAmbientEventList::CAmbientEventList(PKCTRAllocator* allocator) -- hands the base the address of the container at +8, then builds it
// Leaf: ??0CAmbientEventList@@QAE@PAUPKCTRAllocator@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C45660, 79 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Stores the table 0x012B7CA0. Class: libpk/CAmbientEventList.h.
// Naming (kit R1_LIST_CLASSES, 2026-12-24): the self was ??0CVtable_012b7ca0@@QAE@PAX@Z.
// The unit also emits the destructor 0x00C456B0, the deleting destructor 0x00C457A0 and, of the keyed list below it (table 0x012B7C10), the destructor 0x00C45210 and the deleting destructor 0x00C45400: they are Option S thin rows of it.
#include "libpk/CAmbientEventList.h"

namespace {
// Fidelity: scaffolding, not retail: makes this object emit the class's table and its inline functions out of line. File-local; never called.
void EmitCAmbientEventList()
{
    CAmbientEventList list(0);
}
}
