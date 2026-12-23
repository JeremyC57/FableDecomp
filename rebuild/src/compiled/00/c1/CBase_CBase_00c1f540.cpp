// CSingleItemTable::~CSingleItemTable() -- the empty destructor of the one-entry table
// Leaf: ??1CSingleItemTable@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1F540, 7 bytes. Called by the deleting destructor 0x00C35190.
// Shape: compiler-generated: the class declares no destructor (owner, 2026-12-23, for this address); only ~CItemTable is left, which stores 0x012B3444. The item destructors expand it for their member.
// Flags: /EHsc
// Home: a pick-any COMDAT.
// Name: descriptive (libpk has no PDB or RTTI; not in the name lists of Ego_r, FableWin and Ego_d).
#define FABLE_RETAIL_CITEM_TABLES
#include "libpk/CItem.h"

namespace {
// Fidelity: scaffolding, not retail: calls the class's destructor, so that this file emits it as a pick-any copy, as every other unit does.
void DestroyCSingleItemTable(CSingleItemTable* object)
{
    object->CSingleItemTable::~CSingleItemTable();
}
}
