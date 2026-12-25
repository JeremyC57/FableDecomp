// CTCCarriedActionUseFish::OnActionUseInHand(CThing& user) -- aimed at a wall mount, a live creature user gets the action of mounting the fish; otherwise the holder puts the fish away into the inventory
// Leaf: ?OnActionUseInHand@CTCCarriedActionUseFish@@UAEXAAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007EDCD0, 139 bytes (`ret 4`); slot 32 of the class table 0x0123FD5C.
// Name: Ego_r.pdb, FableWin.pdb and the class table (was ?vfunc_32@CTCCarriedActionUseFish@@QAEXPAVCThingCreatureBase@@@Z).
// Callees: CTCCarriedActionUseFish::IsWallMountTargeted 0x007EDB80, CCreatureAction_UseWallMount::CCreatureAction_UseWallMount 0x00843610 (class table
// 0x0127498C, as in OnActionUse 0x007EDBE0), CThingCreatureBase::SetCurrentAction 0x006644F0, ~CBaseIntelligentPointer 0x00A01C10, ~CCreatureActionBase
// 0x00693EF0, CCreatureAction_SheatheItemToInventory::CCreatureAction_SheatheItemToInventory 0x0069FFD0 and its destructor 0x0048C950.
// Shape: two actions of 0xB0 bytes, each passed straight from its constructor.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CCREATUREACTION_USEWALLMOUNT_CLASS
#define FABLE_RETAIL_CCREATUREACTION_USEWALLMOUNT_IMPLICIT_DTOR
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_VT_CTCCARRIEDACTIONUSEFISH
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureAction_UseWallMount.h"
#include "engine/CCreatureAction_SheatheItemToInventory.h"
#include "engine/CTCCarriedActionUseFish.h"

void CTCCarriedActionUseFish::OnActionUseInHand(CThing& user)
{
    if (IsWallMountTargeted(user)) {
        CThingCreatureBase* creature = static_cast<CThingCreatureBase*>(&user);
        if (creature && !creature->IsDead())
            creature->SetCurrentAction(CCreatureAction_UseWallMount(*creature, GetParentThing()));
    } else {
        CThingCreatureBase& holder = static_cast<CThingCreatureBase&>(GetParentThing());
        holder.SetCurrentAction(CCreatureAction_SheatheItemToInventory(holder, 0, 100));
    }
}
