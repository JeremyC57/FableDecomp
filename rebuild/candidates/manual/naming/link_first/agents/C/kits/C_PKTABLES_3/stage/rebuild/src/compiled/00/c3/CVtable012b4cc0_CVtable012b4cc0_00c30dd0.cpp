// CLoadMessageList::CLoadMessageList(PKCTRAllocator* allocator) -- hands the base the address of the container at +8, then builds it
// Leaf: ??0CLoadMessageList@@QAE@PAUPKCTRAllocator@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C30DD0, 79 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Stores the table 0x012B4CC0. Class: libpk/CLoadMessageList.h.
// Naming (kit C_PKTABLES_3, 2026-12-25): the self was ??0CVtable_012b4cc0@@QAE@PAX@Z.
// The unit also emits the destructor 0x00C30E20, the deleting destructor 0x00C30E70 and, of the keyed list below it (table 0x012B4C78), the destructor 0x00C30BD0 and the deleting destructor 0x00C30DB0: they are Option S thin rows of it.
#include "libpk/CLoadMessageList.h"

namespace {
// Fidelity: scaffolding, not retail: makes this object emit the class's table and its inline functions out of line. File-local; never called.
void EmitCLoadMessageList()
{
    CLoadMessageList list(0);
}
}
