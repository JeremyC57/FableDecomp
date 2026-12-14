// CTCActionUsePickUp::OnActionUse(CThing& user) -- base OnActionUse; if the user is a live creature, fetch the pick-up sub-def of the owner's base def and, when the user has the inventory component, set it the action of adding the owner object to its inventory
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007EB110, length 138 bytes (+6 int3 padding). Vtable slot 28 of
// CTCActionUsePickUp (FableWin.pdb: ?OnActionUse@CTCActionUsePickUp@@UAEXAAVCThing@@@Z). `ret 4`.
// Callees: CTCActionUseBase::OnActionUse @ 0x007EAB90 (qualified), CDefClassBase::GetSubDef<CCarryableDef> const @ 0x005CC10E
// (agentNF25b: the body pushes the 'CCarryableDef' literal, so T is CCarryableDef, not the earlier local CPickUpDef; now on
// engine/CDefClassBase_GetSubDef.h with the per-TU no-inline opt-in), CCreatureAction_PickupGameObject::CCreatureAction_PickupGameObject
// (CThingCreatureBase*, CThingObject*) @ 0x007EB030, CThingCreatureBase::SetCurrentAction @ 0x006644F0 (result dropped),
// CBaseIntelligentPointer::~CBaseIntelligentPointer @ 0x00A01C10, ~CCreatureActionBase @ 0x00693EF0 (catalog
// "CPhysicsMeshInfo::~CPhysicsMeshInfo"), the def's virtual slot 1 at count zero.
// Shape: the user reference cast to a creature pointer is null-tested; the def pointer local (esp+8) is zeroed after the push;
// interface 70 (bit 6 of the bitset dword at +0x28) tests as `test byte ptr [esi+28h],40h`; the 0xB0-byte action temporary
// (CCreatureActionBase 0xA8 + PReceivedObject) is destroyed inline with no vtable store (a novtable leaf), the def released
// with no zero store (dead local).
// Layout: retail CThing (+0x20 component bitset, +0x70 PBaseDef object word, +0x91 bit 0 Dead); CTCBase +4 ParentThing.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/007eb110 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?OnActionUse@CTCActionUsePickUp@@UAEXAAVCThing@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CCARRYABLEDEF_OWNER_PASS33
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CCARRYABLEDEF
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CTCACTIONUSEBASE_VSLOTS
#define FABLE_RETAIL_CTCACTIONUSEPICKUP_PASS33
#define FABLE_RETAIL_CTCENEMY_ISENEMYOF_PASS30
#define FABLE_RETAIL_CCREATUREACTIONBASE_ANIMCTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CSoundPair.h"
#include "engine/CCreatureActionBase.h"
#define FABLE_RETAIL_CCREATUREACTION_PICKUPGAMEOBJECT
#define FABLE_RETAIL_CCREATUREACTION_PICKUPGAMEOBJECT_RTTI_DECLS
#define FABLE_RETAIL_PICKUPGAMEOBJECT_ACTIONS_PASS33
#include "engine/CCreatureAction_PickupGameObject.h"
#include "engine/CTCActionUseBase.h"
#include "engine/CThingBaseDef.h"
#include "engine/CCarryableDef.h"
#include "engine/CDefClassBase_GetSubDef.h"

void CTCActionUsePickUp::OnActionUse(CThing& user)
{
    CTCActionUseBase::OnActionUse(user);
    CThingCreatureBase* creature = static_cast<CThingCreatureBase*>(&user);
    if (creature && !creature->IsDead()) {
        CDefPointer<const CCarryableDef> def;
        ParentThing.PeekBaseDef().GetSubDef(&def);
        if (creature->HasTC(TCI_CARRYING))
            creature->SetCurrentAction(CCreatureAction_PickupGameObject(*creature, ParentThing));
    }
}
