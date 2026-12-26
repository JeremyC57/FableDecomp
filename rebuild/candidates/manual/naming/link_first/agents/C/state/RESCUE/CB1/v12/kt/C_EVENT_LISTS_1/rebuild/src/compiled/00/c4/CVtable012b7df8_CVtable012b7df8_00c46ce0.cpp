// CRegionNodeList::CRegionNodeList(PKCTRAllocator* allocator) -- hands the base the address of the container at +8, then builds it
// Leaf: ??0CRegionNodeList@@QAE@PAUPKCTRAllocator@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C46CE0, 79 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Stores the table 0x012B7DF8. Class: libpk/CRegionNodeList.h.
// Naming (kit R1_LIST_CLASSES, 2026-12-24): the self was ??0CVtable_012b7df8@@QAE@PAX@Z.
// The unit also emits the destructor 0x00C46D30, the deleting destructor 0x00C46D80 and, of the keyed list below it (table 0x012B7DB0), the destructor 0x00C46AE0 and the deleting destructor 0x00C46CC0: they are Option S thin rows of it.
#include "libpk/CRegionNodeList.h"

namespace {
// Fidelity: scaffolding, not retail: makes this object emit the class's table and its inline functions out of line. File-local; never called.
void EmitCRegionNodeList()
{
    CRegionNodeList list(0);
}
}
