// CTCActionUsePutInInventory::OnActionUse(CThing& user) -- base OnActionUse, then when the user is a live creature and this component's thing is an object (type 5) the user gets a CCreatureAction_AddRealObjectToInventory(user, thing) temporary as its current action
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007EB390, length 96 bytes.
// Leaf: ?OnActionUse@CTCActionUsePutInInventory@@UAEXAAVCThing@@@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Callees: CTCActionUseBase::OnActionUse(CThing&) @ 0x007EAB90 (an empty `ret 4`, called non-virtually; the manifest's "$E2"
// is propagated), CCreatureAction_AddRealObjectToInventory::CCreatureAction_AddRealObjectToInventory(CThingCreatureBase&,
// CThingObject&) @ 0x007EB2D0, CThingCreatureBase::SetCurrentAction @ 0x006644F0, CBaseIntelligentPointer::
// ~CBaseIntelligentPointer @ 0x00A01C10, CCreatureActionBase::~CCreatureActionBase @ 0x00693EF0 (the manifest's
// "CPhysicsMeshInfo::~CPhysicsMeshInfo" is propagated). Slot 28 = OnActionUse (Ego_r.pdb).
// Retail CThing: the type byte at +0x10 (5 = object, as the landed script-interface bodies read it) and the `Dead` bit 0 of
// the flag byte at +0x91 (Ego_r.pdb +0xa1, the retail layout is 0x10 bytes narrower before it).
// Shape: `&user` is null-tested (VC7.1 does not assume a reference is non-null); the 0xb0-byte action temporary has an
// IMPLICIT destructor -- its CIntelligentPointer member at +0xa8 is destroyed (base destructor directly) then the base
// action destructor, with no vtable store.
// Class CCreatureAction_AddRealObjectToInventory (account C, 2026-12-25): the shared headers in place of the local copies of the action, its base, the smart pointer and the creature.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_ANIMCTOR
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingObject.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_AddRealObjectToInventory.h"
class CTCBase { public:                               // engine/CTCBase.h layout, modelled polymorphic
    virtual void v00();
    CThing* ParentThing;                       // +0x04
    bool    ToBeRemoved;                       // +0x08
    bool    IsInGlobalUpdateTCs;               // +0x09
};

class CTCActionUseBase : public CTCBase { public:
    unsigned char _pad0c[8];                   // +0x0c PActionUseDef, +0x10 Usable
    virtual void OnActionUse(CThing& user);    // slot 28: 0x007EAB90
};

struct CTCActionUsePutInInventory : CTCActionUseBase {
    virtual void OnActionUse(CThing& user);
};

void CTCActionUsePutInInventory::OnActionUse(CThing& user)
{
    CTCActionUseBase::OnActionUse(user);
    CThingCreatureBase* creature = static_cast<CThingCreatureBase*>(&user);
    if (creature && !creature->IsDead() && ParentThing->GetType() == 5)
        creature->SetCurrentAction(CCreatureAction_AddRealObjectToInventory(*creature, *static_cast<CThingObject*>(ParentThing)));
}
