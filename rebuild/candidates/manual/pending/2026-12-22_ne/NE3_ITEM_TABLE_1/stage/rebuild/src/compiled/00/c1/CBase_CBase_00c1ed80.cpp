// CItem::~CItem() -- the empty destructor of the item root
// Leaf: ??1CItem@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1ED80, 7 bytes. Only unwind funclets of the item classes jump to it; the item destructors expand it.
// Shape: the body is the inline one of libpk/CItem.h. Home: rule 3, shape (b): a pick-any COMDAT.
// Name: descriptive (libpk has no PDB or RTTI; not in the name lists of Ego_r, FableWin and Ego_d).
#define FABLE_RETAIL_CITEM_TABLES
#include "libpk/CItem.h"

#pragma inline_depth(0)
namespace {
// Fidelity: scaffolding, not retail: calls the class's destructor, so that this file emits it as a pick-any copy, as every other unit does.
void DestroyCItem(CItem* object)
{
    object->CItem::~CItem();
}
}
#pragma inline_depth()
