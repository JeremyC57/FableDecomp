// CNamedItem::~CNamedItem() -- destroys the name, then the hash-keyed item
// Leaf: ??1CNamedItem@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C202F0, 74 bytes. Called by the deleting destructor 0x00C202D0 (slot 8 of table 0x012B3600).
// Shape: compiler-generated: the class declares no destructor (owner, 2026-12-23, for this address). A written-out body would store the class table 0x012B3600 first; retail does not.
//   ~CHashedItem 0x00C1FEA0 is expanded; the unwind funclet 0x012129F0 calls it.
// Flags: /EHsc
// Home: a pick-any COMDAT.
// Callee: CString::~CString 0x00C0BA40.
// Name: descriptive (libpk has no PDB or RTTI; not in the name lists of Ego_r, FableWin and Ego_d).
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CNAMEDITEM_CTOR
#define FABLE_RETAIL_CITEM_TABLES
#include "libpk/CItem.h"

namespace {
// Fidelity: scaffolding, not retail: calls the class's destructor, so that this file emits it as a pick-any copy, as every other unit does.
void DestroyCNamedItem(CNamedItem* object)
{
    object->CNamedItem::~CNamedItem();
}
}
