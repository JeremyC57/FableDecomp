// CTCCarriedActionUseWallMount::OnActionUse(CThing& user) -- base OnActionUse; a live creature user gets the action of using the wall mount; otherwise the holder's inventory item goes back into the inventory
// Leaf: ?OnActionUse@CTCCarriedActionUseWallMount@@UAEXAAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007EDDF0, 158 bytes (`ret 4`); slot 28 of the class table 0x0123FE6C.
// Callees: CTCActionUseBase::OnActionUse 0x007EAB90, CCreatureAction_UseWallMount::CCreatureAction_UseWallMount 0x00843610 (class table 0x0127498C, as in
// CTCCarriedActionUseFish::OnActionUse 0x007EDBE0; the old text named it after CCreatureAction_DeclarePlayerACriminal), CThingCreatureBase::SetCurrentAction 0x006644F0,
// ~CBaseIntelligentPointer 0x00A01C10, ~CCreatureActionBase 0x00693EF0, CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound 0x0040F020,
// CTCInventoryItem::ReturnToInventory 0x005D8E50.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CCREATUREACTION_USEWALLMOUNT_CLASS
#define FABLE_RETAIL_CCREATUREACTION_USEWALLMOUNT_IMPLICIT_DTOR
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTCINVENTORYITEM
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureAction_UseWallMount.h"
#include "engine/CTCInventoryItem.h"
#include "engine/CTCCarriedActionUseWallMount.h"

void CTCCarriedActionUseWallMount::OnActionUse(CThing& user)
{
    CTCCarriedActionUseBase::OnActionUse(user);
    CThingCreatureBase* creature = static_cast<CThingCreatureBase*>(&user);
    if (creature && !creature->IsDead())
        creature->SetCurrentAction(CCreatureAction_UseWallMount(*creature, GetParentThing()));
    else {
        CTCInventoryItem* item;
        if (ParentThing->GetTC(&item))
            item->ReturnToInventory();
    }
}
