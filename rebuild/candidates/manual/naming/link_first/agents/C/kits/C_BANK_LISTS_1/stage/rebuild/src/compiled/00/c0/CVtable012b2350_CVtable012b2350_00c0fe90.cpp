// CDriverList::CDriverList(long mode) -- the list of a sound bank's drivers by their sample: hands the base the address of the container at +8, then builds it with the mode
// Leaf: ??0CDriverList@@QAE@J@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0FE90, 79 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Stores the table 0x012B2350. The bank's constructor 0x00C0EDF0 has the same code inline for its member at +0x50.
// Naming (kit C_BANK_LISTS_1, 2026-12-23): the self was ??0CVtable_012b2350@@QAE@PAX@Z.
// The unit also emits the destructor 0x00C0F580, the deleting destructor 0x00C0FB80 and, of the keyed list below it (table 0x012B2488), the destructor 0x00C0F040 and the deleting destructor 0x00C0FD50: they are Option S thin rows of it.
#define FABLE_RETAIL_BANK_LISTS
#include "libpk/CStreamSoundBank.h"

namespace {
// Fidelity: scaffolding, not retail: makes this object emit the class's table and its inline functions out of line. File-local; never called.
void EmitCDriverList()
{
    CDriverList list(1);
}
}
