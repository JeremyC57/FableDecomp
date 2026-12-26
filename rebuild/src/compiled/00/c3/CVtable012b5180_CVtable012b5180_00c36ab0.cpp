// CAllocationRegistry::CAllocationRegistry(PKCTRAllocator* allocator) -- hands the base the address of the container at +8, then builds it
// Leaf: ??0CAllocationRegistry@@QAE@PAUPKCTRAllocator@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C36AB0, 79 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Stores the table 0x012B5180. Class: libpk/CAmbientEmitterList.h.
// Naming (kit C_PKTABLES_3, 2026-12-25): the self was ??0CVtable_012b5180@@QAE@PAX@Z.
// The unit also emits the destructor 0x00C36B00, the deleting destructor 0x00C36B50 and, of the keyed list below it (table 0x012B5138), the destructor 0x00C368B0 and the deleting destructor 0x00C36A90: they are Option S thin rows of it.
#include "libpk/CAmbientEmitterList.h"

namespace {
// Fidelity: scaffolding, not retail: makes this object emit the class's table and its inline functions out of line. File-local; never called.
void EmitCAllocationRegistry()
{
    CAllocationRegistry list(0);
}
}
