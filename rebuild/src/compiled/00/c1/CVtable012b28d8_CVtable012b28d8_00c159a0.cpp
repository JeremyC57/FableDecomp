// CSoundAtmosBankChannelList::CSoundAtmosBankChannelList(PKCTRAllocator*) -- every channel of the system, by the bank of its group: hands the base the address of the tree at +8, then builds the tree with the allocator
// Leaf: ??0CSoundAtmosBankChannelList@@QAE@PAUPKCTRAllocator@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C159A0, 79 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Stores the table 0x012B28D8. The constructor 0x00C14E40 of the atmosphere system has the same code inline for its member at +0x40; nothing calls this copy.
// Naming (kit C_EVENT_LISTS_1, 2026-12-23): the self was ??0CVtable_012b28d8@@QAE@PAX@Z.
// The unit also emits the destructor 0x00C154F0, the deleting destructor 0x00C15660 and, of the list class below it (table 0x012B2968), the destructor 0x00C15170 and the deleting destructor 0x00C158E0: they are Option S thin rows of it.
#include "libpk/CSoundAtmos.h"

namespace {
// Fidelity: scaffolding, not retail: makes this object emit the class's table and its inline functions out of line. File-local; never called.
void EmitCSoundAtmosBankChannelList()
{
    CSoundAtmosBankChannelList list(0);
}
}
