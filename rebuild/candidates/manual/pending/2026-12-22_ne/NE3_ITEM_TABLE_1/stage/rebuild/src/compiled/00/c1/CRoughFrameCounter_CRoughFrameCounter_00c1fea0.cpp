// CHashedItem::~CHashedItem() -- the empty destructor of the hash-keyed item: its table member, then the item root
// Leaf: ??1CHashedItem@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1FEA0, 14 bytes. Called by the deleting destructor 0x00C1FEB0 (slot 8 of table 0x012B3474).
// Shape: compiler-generated: the class declares no destructor (owner, 2026-12-23, for this address); the member at +8 leaves the table 0x012B3444 of CItemTable, ~CItem leaves 0x012B3420.
// Flags: /EHsc
// Home: a pick-any COMDAT. ~CNamedItem 0x00C202F0 expands it.
// Name: descriptive (libpk has no PDB or RTTI; not in the name lists of Ego_r, FableWin and Ego_d).
#define FABLE_RETAIL_CITEM_TABLES
#include "libpk/CItem.h"

namespace {
// Fidelity: scaffolding, not retail: calls the class's destructor, so that this file emits it as a pick-any copy, as every other unit does.
void DestroyCHashedItem(CHashedItem* object)
{
    object->CHashedItem::~CHashedItem();
}
}
