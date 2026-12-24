// CDeferredTriggerList::CDeferredTriggerList(long mode) -- the list of a sound bank's deferred triggers by their key: hands the base the address of the container at +8, then builds it with the mode
// Leaf: ??0CDeferredTriggerList@@QAE@J@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0FEE0, 79 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Stores the table 0x012B23A0. The bank's constructor 0x00C0EDF0 has the same code inline for its member at +0x60.
// Naming (kit C_BANK_LISTS_1, 2026-12-23): the self was ??0CVtable_012b23a0@@QAE@PAX@Z.
// The unit also emits the destructor 0x00C0F780, the deleting destructor 0x00C0FBA0 and, of the keyed list below it (table 0x012B24D0), the destructor 0x00C0F050 and the deleting destructor 0x00C0FD90: they are Option S thin rows of it.
#define FABLE_RETAIL_BANK_LISTS
#include "libpk/CStreamSoundBank.h"

namespace {
// Fidelity: scaffolding, not retail: makes this object emit the class's table and its inline functions out of line. File-local; never called.
void EmitCDeferredTriggerList()
{
    CDeferredTriggerList list(1);
}
}
