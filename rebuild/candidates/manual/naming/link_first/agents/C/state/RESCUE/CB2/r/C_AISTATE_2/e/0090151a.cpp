// CAIStateGroup_StealStealableItem::CAIStateGroup_StealStealableItem() -- base, own vtable, three intelligent pointers, no cleanup pending.
// Leaf: ??0CAIStateGroup_StealStealableItem@@QAE@XZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0090151A, length 71 bytes.
// Callees: CAIStateGroupBase::CAIStateGroupBase() @ 0x008FD255, CBaseIntelligentPointer::CBaseIntelligentPointer()
// @ 0x00A01B10 three times (PStealableItem +0x14 and PPreviouslyCarriedItem +0x24: vtable 0x01238C6C =
// CIntelligentPointer<CThing>; PEscapePoint +0x1c: vtable 0x01237F1C = CIntelligentPointer<const CThing>).
// Own vtable 0x0128CC60 is CAIStateGroup_StealStealableItem's (rtti-vtables), not RecoverStealableItem's as the
// manifest label says; the engine header for StealStealableItem has NeedsCleanup at +0x38, which is the byte the
// body clears. Pragma: `#pragma optimize("s", on)` -- the shared <CThing> vtable constant is hoisted into ebx
// across the two member constructors (size optimisation).
// Class (account C, 2026-12-27): on engine/CAIStateGroup_StealStealableItem.h; the class table 0x0128CC60 has all slots of Fable.exe. Before, a local model with fewer virtual functions.
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_STEALSTEALABLEITEM
#define FABLE_RETAIL_CAISTATEGROUP_STEALSTEALABLEITEM_VIRTUALS
#define FABLE_RETAIL_CAISTATEGROUP_STEALSTEALABLEITEM_ISRUNNABLE
#define FABLE_RETAIL_CAISTATEGROUP_STEALSTEALABLEITEM_RTTI_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_STEALSTEALABLEITEM_ALLOC_DECLS
#include "fable_string.h"
// The deleting destructors of CIntelligentPointer<CThing> and <const CThing> are speed-mode code in Fable.exe (0x004A9710, 0x0048A4F0), this file is size-mode code.
#include "engine/CIntelligentPointer.h"
#define FABLE_SPEED_DELETING_DTOR_ITEM CThing
#include "engine/CIntelligentPointer_SpeedDeletingDtor.h"
#define FABLE_SPEED_DELETING_DTOR_ITEM const CThing
#define FABLE_SPEED_DELETING_DTOR_ITEM_DECLARED
#include "engine/CIntelligentPointer_SpeedDeletingDtor.h"
#include "engine/CAIStateGroup_StealStealableItem.h"

CAIStateGroup_StealStealableItem::CAIStateGroup_StealStealableItem()
    : CAIStateGroupBase()
    , PStealableItem()
    , PEscapePoint()
    , PPreviouslyCarriedItem()
{
    NeedsCleanup = false;
}
