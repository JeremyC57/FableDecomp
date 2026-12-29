// CIsSeatWithSpaceOwnedBy::operator()(const CIntelligentPointer<CThing>& item) const -- the item-pointer twin (0x00945E70): the item's thing must be of object kind 5 (byte +0x10) instead of out of limbo; then a seat (type-flag bit 16 or 17), owned by POwner (its owned-entity component, kind 0x33, names POwner; with no POwner the seat must be unowned), whose user-action-point component (kind 0x2d) still has a free point
// Leaf: ??RCIsSeatWithSpaceOwnedBy@?A0x4bf27ef4@@QBE_NABV?$CIntelligentPointer@VCThing@@@@@Z
// Name: FableWin.pdb ??RCIsSeatWithSpaceOwnedBy@?A0x...@@QBE_NABV?$CIntelligentPointer@VCThing@@@@@Z; its caller 0x00946020 has this name too.
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90). Spellings unified: own ??RCIsSeatWithSpaceOwnedBy@@QBE_NABUCBaseIntelligentPointer@@@Z -> ??RCIsSeatWithSpaceOwnedBy@@QBE_NABVCBaseIntelligentPointer@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00945E70, 223 bytes, `ret 4` (the byte twin of 0x009109B0 after its first test).
// Callees: the thing's virtual type-flags getter (slot 48, +0xc0, called twice), the const component-map LowerBound @
//   0x004365B0, CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (the owned-entity component's POwner),
//   CTCUserActionPointBase::IsActionPointFree @ 0x007FEBF0.
// Layout: Ego_r.pdb CIsSeatWithSpaceOwnedBy {POwner +0}; CTCOwnedEntity (packed) POwner +0x0d; retail CThing: component
//   bitset +0x20 (kinds 0x2d / 0x33 = bits 13 / 19 of the word at +0x24), map +0x44, InLimbo bit 5 of +0x91 (the landed
//   CIsNearCampfireWithSpace 0x00939A50 model).
// Shape: nested tests sharing one `xor al,al` exit; the two flag bits are `(unsigned char)(flags >> n) & 1` with a
//   second virtual call; the ownership test is a `mismatch` bool set in an if/else on POwner (the owned arm
//   `!owned || !ownedBit || owner != POwner`, the unowned arm `owned`) and tested once: VC7.1 threads it, so the owned
//   arm's compare jumps into the unowned arm's `jne`. The owner is read through a direct component-map Find (the mask was
//   already tested as ownedBit; the out-parameter GetInterface form pops edi early and compares from memory); the
//   free-point test returns through its own `mov al,1` exit.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGOBJECT
#define FABLE_RETAIL_CTHINGOBJECT_HASPROPERTY
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCUSERACTIONPOINTBASE
#define FABLE_RETAIL_CTCUSERACTIONPOINTBASE_ACTIONPOINTFREE_PASS26
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingObject.h"
#include "engine/CVectorMap.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCOwnedEntity.h"
#include "engine/CTCUserActionPointBase.h"

namespace {
class CIsSeatWithSpaceOwnedBy {
public:
    CThing* POwner;                                // +0x00
    bool operator()(const CIntelligentPointer<CThing>& item) const;
};
}

bool CIsSeatWithSpaceOwnedBy::operator()(const CIntelligentPointer<CThing>& item) const
{
    const CThing* thing = item.Get();
    if (thing->GetType() == 5) {
        const CThingObject* object = static_cast<const CThingObject*>(thing);
        if (object->HasProperty(16) || object->HasProperty(17)) {
            bool is_owned = thing->HasTC(TCI_OWNED_ENTITY);
            const CTCOwnedEntity* owned;
            bool wrong_owner;
            if (POwner)
                wrong_owner = !is_owned || !thing->PeekTC(TCI_OWNED_ENTITY, &owned) || owned->GetPOwner() != POwner;
            else
                wrong_owner = is_owned;
            if (wrong_owner)
                return false;
            const CTCUserActionPointBase* points;
            if (thing->PeekTC(TCI_SINGLE_USER_ACTION_POINTS, &points) && points->IsActionPointFree())
                return true;
        }
    }
    return false;
}
