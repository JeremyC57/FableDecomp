// CSoundAtmosChannelList::CSoundAtmosChannelList(PKCTRAllocator*) -- the channels of one atmosphere: hands the base the address of the tree at +8, then builds the tree with the allocator
// Leaf: ??0CSoundAtmosChannelList@@QAE@PAUPKCTRAllocator@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2CFE0, 79 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Stores the table 0x012B46B8. The constructor 0x00C2CBD0 of the atmosphere has the same code inline; nothing calls this copy.
// Naming (kit C_EVENT_LISTS_1, 2026-12-26): the self was ??0CVtable_012b46b8@@QAE@PAX@Z.
#include "libpk/CSoundAtmos.h"

namespace {
// Fidelity: scaffolding, not retail: makes this object emit the inline constructor out of line. File-local; never called.
void EmitCSoundAtmosChannelList()
{
    CSoundAtmosChannelList list(0);
}
}
