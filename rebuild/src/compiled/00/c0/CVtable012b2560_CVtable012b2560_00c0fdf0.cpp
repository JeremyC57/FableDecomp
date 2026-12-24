// CBufferedSampleList::CBufferedSampleList(long mode) -- the list of a sound bank's buffered samples by their position: hands the base the address of the container at +8, then builds it with the mode
// Leaf: ??0CBufferedSampleList@@QAE@J@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0FDF0, 79 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Stores the table 0x012B2560. The bank's constructor 0x00C0EDF0 has the same code inline for its member at +0x38.
// Naming (kit C_BANK_LISTS_1, 2026-12-23): the self was ??0CVtable_012b2560@@QAE@PAX@Z.
// The unit also emits the destructor 0x00C0FE40, the deleting destructor 0x00C0FF80 and, of the keyed list below it (table 0x012B2440), the destructor 0x00C0F4D0 and the deleting destructor 0x00C0FD10: they are Option S thin rows of it.
#define FABLE_RETAIL_BANK_LISTS
#include "libpk/CStreamSoundBank.h"

namespace {
// Fidelity: scaffolding, not retail: makes this object emit the class's table and its inline functions out of line. File-local; never called.
void EmitCBufferedSampleList()
{
    CBufferedSampleList list(1);
}
}
