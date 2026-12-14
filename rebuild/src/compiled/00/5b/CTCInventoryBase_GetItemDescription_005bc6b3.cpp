// CTCInventoryBase::GetItemDescription(CWideString*, long, bool) -- base version: the item def's description text into `out` (the bool is unused here)
// NF419 (2026-11-25): no `#pragma optimize("y", off)`: this row's object is byte-identical without it (size mode keeps the
//   leaf's frame; T3 nf416 audit).
// WN1B (wfn1, 2026-12-01; one-binder closure, co-binder of 0x005B5CF8 found by the old-spelling census): the description callee
//   0x005D9630 is the static `__fastcall` CTCInventoryItem::GetDetails(long) (Ego_r.pdb / FableWin.pdb
//   ?GetDetails@CTCInventoryItem@@SI?AVCWideString@@J@Z, the target's self), declared by engine/CTCInventoryItem.h's
//   FABLE_RETAIL_CTCINVENTORYITEM_DETAILS opt-in (as the landed 0x005C3444 binds it). Was the free stand-in
//   ?GetItemDefDescription@@YI?AVCWideString@@J@Z.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   Retail: Fable.exe (TLC, VC7.1) function @ 0x005BC6B3, length 35 bytes.
//   Callees: CTCInventoryItem::GetDetails @ 0x005D9630 (`__fastcall`, CWideString returned through the hidden
//   pointer in ecx, the def index in edx), CWideString::operator=(const CWideString&) @ 0x0099B7D0,
//   CWideString::~CWideString @ 0x0099B510.
//   Pragmas: frame-pointer size TU (`optimize("s", on)`).
//   Shape: `this` is never read; the temporary description is homed in the dead `defIndex` slot ([ebp+0Ch]),
//   assigned into `out`, then destroyed. Same (out, long, bool) signature as the landed overrides
//   0x005BEAD5 / 0x005BF2ED.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/005bc6b3 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?GetItemDescription@CTCInventoryBase@NInventory@@UBEXAAVCWideString@@J_N@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_CTCINVENTORYITEM_DETAILS
#include "engine/NInventory_CTCInventoryBase.h"
#include "engine/CTCInventoryItem.h"

#pragma optimize("s", on)
void NInventory::CTCInventoryBase::GetItemDescription(CWideString& text, long itemDefIndex, bool) const
{
    text = CTCInventoryItem::GetDetails(itemDefIndex);
}
