// CEmitterKeyIndex::CEmitterKeyIndex(PKCTRAllocator* allocator) -- hands the base the address of the container at +8, then builds it
// Leaf: ??0CEmitterKeyIndex@@QAE@PAUPKCTRAllocator@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2C520, 79 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Stores the table 0x012B4510. Class: libpk/CEmitterLists.h.
// Naming (kit C_PKTABLES_3, 2026-12-25): the self was ??0CVtable_012b4510@@QAE@PAX@Z.
// The unit also emits the destructor 0x00C2C170, the deleting destructor 0x00C2C2D0 and, of the keyed list below it (table 0x012B45A0), the destructor 0x00C2BFA0 and the deleting destructor 0x00C2C460: they are Option S thin rows of it.
#include "libpk/CEmitterLists.h"

namespace {
// Fidelity: scaffolding, not retail: makes this object emit the class's table and its inline functions out of line. File-local; never called.
void EmitCEmitterKeyIndex()
{
    CEmitterKeyIndex list(0);
}
}
