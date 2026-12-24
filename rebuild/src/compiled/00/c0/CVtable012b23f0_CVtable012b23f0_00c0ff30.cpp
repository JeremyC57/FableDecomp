// CDriverGroupList::CDriverGroupList(PKCTRAllocator* allocator) -- the list of a sound bank's driver groups by their number: hands the base the address of the container at +8, then builds the tree with the allocator
// Leaf: ??0CDriverGroupList@@QAE@PAUPKCTRAllocator@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0FF30, 79 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Stores the table 0x012B23F0. The bank's constructor 0x00C0EDF0 has the same code inline for its member at +0x74.
// Naming (kit C_BANK_LISTS_1, 2026-12-23): the self was a function without a // Leaf: line.
// The unit also emits the destructor 0x00C0F980, the deleting destructor 0x00C0FBC0 and, of the keyed list below it (table 0x012B2518), the destructor 0x00C0F060 and the deleting destructor 0x00C0FDD0: they are Option S thin rows of it.
#define FABLE_RETAIL_BANK_LISTS
#include "libpk/CStreamSoundBank.h"

namespace {
// Fidelity: scaffolding, not retail: makes this object emit the class's table and its inline functions out of line. File-local; never called.
void EmitCDriverGroupList()
{
    CDriverGroupList list(0);
}
}
