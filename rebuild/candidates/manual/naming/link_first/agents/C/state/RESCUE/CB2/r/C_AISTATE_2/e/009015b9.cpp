// CAIStateGroup_RecoverStealableItem::CAIStateGroup_RecoverStealableItem() -- base ctor, own vtable, three intelligent pointers, NeedsCleanup = false
// Leaf: ??0CAIStateGroup_RecoverStealableItem@@QAE@XZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail 0x009015B9, 0x47 bytes. Manifest label "CAIStateGroup_TrollLarge_Constructor" (_global) is wrong: the vtable
// stored at +0 is 0x0128CC9C, whose RTTI type descriptor reads `.?AVCAIStateGroup_RecoverStealableItem@@`.
// Callees: CAIStateGroupBase::CAIStateGroupBase @ 0x008FD255 (out of line), CBaseIntelligentPointer::
// CBaseIntelligentPointer @ 0x00A01B10 (base of each inlined CIntelligentPointer<T> constructor).
// Member vtables (RTTI): CIntelligentPointer<CThing> 0x01238C6C (+0x14, +0x24, held in ebx and reused),
// CIntelligentPointer<const CThing> 0x01237F1C (+0x1c).
// Layout from engine/CAIStateGroup_RecoverStealableItem.h (PDB names): PStealableItem +0x14, PTargetPoint +0x1c,
// PPreviouslyCarriedItem +0x24, GotActionPoint +0x2c, ActionPointIndex +0x30, ReachedDestination +0x34,
// PickUpActionID +0x38, NeedsCleanup +0x3c.
// Shape: base ctor, own vtable store (scheduled after the first member's `lea`), the three pointer members in
// declaration order, and the one initialised scalar (NeedsCleanup) last -- an init-list entry in declaration order.
// Pragma: optimize("s") -- the size TU loads a vtable constant used twice or more into a callee-saved register.
// Class (account C, 2026-12-27): on engine/CAIStateGroup_RecoverStealableItem.h; the class table 0x0128CC9C has all slots of Fable.exe. Before, a local model with fewer virtual functions.
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_RECOVERSTEALABLEITEM
#define FABLE_RETAIL_CAISTATEGROUP_RECOVERSTEALABLEITEM_VIRTUALS
#define FABLE_RETAIL_CAISTATEGROUP_RECOVERSTEALABLEITEM_UPDATE
#define FABLE_RETAIL_CAISTATEGROUP_RECOVERSTEALABLEITEM_RTTI_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_RECOVERSTEALABLEITEM_ALLOC_DECLS
#include "fable_string.h"
// The deleting destructors of CIntelligentPointer<CThing> and <const CThing> are speed-mode code in Fable.exe (0x004A9710, 0x0048A4F0), this file is size-mode code.
#include "engine/CIntelligentPointer.h"
#define FABLE_SPEED_DELETING_DTOR_ITEM CThing
#include "engine/CIntelligentPointer_SpeedDeletingDtor.h"
#define FABLE_SPEED_DELETING_DTOR_ITEM const CThing
#define FABLE_SPEED_DELETING_DTOR_ITEM_DECLARED
#include "engine/CIntelligentPointer_SpeedDeletingDtor.h"
#include "engine/CAIStateGroup_RecoverStealableItem.h"

CAIStateGroup_RecoverStealableItem::CAIStateGroup_RecoverStealableItem()
    : CAIStateGroupBase()
    , PStealableItem()
    , PTargetPoint()
    , PPreviouslyCarriedItem()
    , NeedsCleanup(false)
{
}
