// CItemList::CItemList(long mode) -- the list by the item's hash over a container of its own: hands the base the address of the container at +8, then builds it with the mode
// Leaf: ??0CItemList@@QAE@J@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0A610, 79 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Stores the table 0x012B1B78. The class is in libpk/CItem.h; the dispatcher's constructor 0x00C0A6D0 has the same code inline.
// Naming (kit NE3_ITEM_LISTS_1, 2026-12-23): the class, its base and its container were models of this row.
// The unit also emits the destructor 0x00C09B70, the deleting destructor 0x00C09DC0 and, of the keyed list below it (table 0x012B1D98), the destructor 0x00C098C0 and the deleting destructor 0x00C0A4F0: they are Option S thin rows of it.
#include "libpk/CItemList.h"

namespace {
// Fidelity: scaffolding, not retail: makes this object emit the class's table and its inline functions out of line. File-local; never called.
void EmitCItemList()
{
    CItemList list(1);
}
}
