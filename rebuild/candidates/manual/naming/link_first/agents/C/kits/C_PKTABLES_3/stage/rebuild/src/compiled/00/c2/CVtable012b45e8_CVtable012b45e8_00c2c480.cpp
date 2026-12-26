// CEmitterSourceIndex::CEmitterSourceIndex(PKCTRAllocator* allocator) -- hands the base the address of the container at +8, then builds it
// Leaf: ??0CEmitterSourceIndex@@QAE@PAUPKCTRAllocator@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2C480, 79 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Stores the table 0x012B45E8. Class: libpk/CEmitterLists.h.
// Naming (kit C_PKTABLES_3, 2026-12-25): the self was ??0CVtable_012b45e8@@QAE@PAX@Z.
// The unit also emits the destructor 0x00C2C4D0, the deleting destructor 0x00C2C570 and, of the keyed list below it (table 0x012B4558), the destructor 0x00C2C0C0 and the deleting destructor 0x00C2C420: they are Option S thin rows of it.
#include "libpk/CEmitterLists.h"

namespace {
// Fidelity: scaffolding, not retail: makes this object emit the class's table and its inline functions out of line. File-local; never called.
void EmitCEmitterSourceIndex()
{
    CEmitterSourceIndex list(0);
}
}
