// CItemTable::`scalar deleting destructor'(unsigned int flags) -- the destructor, then free the object when bit 0 is set
// Leaf: ??_GCItemTable@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1EDE0, 31 bytes. Slot 11 of table 0x012B3444.
// Shape: the compiler writes it with the class table; the empty inline destructor is expanded.
// Name: descriptive (libpk has no PDB or RTTI; not in the name lists of Ego_r, FableWin and Ego_d).
#define FABLE_RETAIL_CITEM_TABLES
#include "libpk/CItem.h"

#pragma inline_depth(0)
namespace {
// Fidelity: scaffolding, not retail: calls the class's destructor, so that this file emits it as a pick-any copy, as every other unit does.
void DestroyCItemTable(CItemTable* object)
{
    object->CItemTable::~CItemTable();
}
}
#pragma inline_depth()
