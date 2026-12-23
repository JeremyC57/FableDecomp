// CKeyedItem::~CKeyedItem() -- the empty destructor of the id-keyed item: its table member, then the item root
// Leaf: ??1CKeyedItem@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1FEF0, 14 bytes. Called by the deleting destructor 0x00C1FED0 (slot 8 of table 0x012B3498).
// Shape: compiler-generated: the class declares no destructor (owner, 2026-12-23, for this address); the member at +8 leaves the table 0x012B3444 of CItemTable, ~CItem leaves 0x012B3420.
// Flags: /EHsc
// Home: a pick-any COMDAT.
// Name: descriptive (libpk has no PDB or RTTI; not in the name lists of Ego_r, FableWin and Ego_d).
#define FABLE_RETAIL_CITEM_TABLES
#include "libpk/CItem.h"

namespace {
// Fidelity: scaffolding, not retail: calls the class's destructor, so that this file emits it as a pick-any copy, as every other unit does.
void DestroyCKeyedItem(CKeyedItem* object)
{
    object->CKeyedItem::~CKeyedItem();
}
}
