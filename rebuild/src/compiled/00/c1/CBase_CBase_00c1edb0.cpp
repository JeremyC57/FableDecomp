// CItemTable::~CItemTable() -- the empty destructor of the table interface
// Leaf: ??1CItemTable@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1EDB0, 7 bytes. Only unwind funclets of the table classes jump to it; the table destructors expand it.
// Shape: the body is the inline one of libpk/CItem.h. Home: rule 3, shape (b): a pick-any COMDAT.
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
