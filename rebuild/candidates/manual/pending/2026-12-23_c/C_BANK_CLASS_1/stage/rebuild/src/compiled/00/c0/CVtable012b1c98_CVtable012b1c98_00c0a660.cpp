// CSoundSystemList::CSoundSystemList(PKCTRAllocator*) -- the banks of the sound system: hands the base the address of the tree at +8, then builds the tree with the allocator
// Leaf: ??0CSoundSystemList@@QAE@PAUPKCTRAllocator@@@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0A660, 79 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Stores the table 0x012B1C98. The constructor 0x00C094A0 of the sound system has the same code inline for its member at +0x04; nothing calls this copy.
// Naming (kit C_BANK_CLASS_1, 2026-12-26): the self was ??0CVtable_012b1c98@@QAE@PAX@Z.
// The unit also emits the destructor 0x00C0A160, the deleting destructor 0x00C0A470 and, of the list class below it (table 0x012B1DE0), the destructor 0x00C09DB0 and the deleting destructor 0x00C0A530: they are Option S thin rows of it.
#define FABLE_RETAIL_BANK_CLASS
#include "libpk/CSoundSystemOwner.h"

namespace {
// Fidelity: scaffolding, not retail: makes this object emit the class's table and its inline functions out of line. File-local; never called.
void EmitCSoundSystemList()
{
    CSoundSystemList list(0);
}
}
