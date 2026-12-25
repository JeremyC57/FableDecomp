// CTCCarriedActionUseBase::OnActionUseInHand(CThing& user) -- default use of a carried item in the hand: the creature puts it back into the inventory (priority 100)
// Leaf: ?OnActionUseInHand@CTCCarriedActionUseBase@@UAEXAAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007ECE60, length 123 bytes (`ret 4`); slot 32 of the class table 0x0123F894 and of the classes that do not override it.
// Name: FableWin.pdb and the class table (slot 32, behind IsToActuallyUse...). Callees: CCreatureAction_SheatheItemToInventory(CThingCreatureBase&, CCreatureActionBase*, long)
// 0x0069FFD0, CThingCreatureBase::SetCurrentAction 0x006644F0 (result dropped), ~CCreatureActionBase 0x00693EF0, operator delete 0x00BFE9BC.
// Shape: the action is a temporary that goes straight into the call; its implicit destructor releases PFollowUpAction inline.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTION_SHEATHEITEMTOINVENTORY_IMPLICIT_DTOR
#define FABLE_RETAIL_VT_CTCCARRIEDACTIONUSEBASE
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_SheatheItemToInventory.h"
#include "engine/CTCCarriedActionUseBase.h"

void CTCCarriedActionUseBase::OnActionUseInHand(CThing& user)
{
    CThingCreatureBase& creature = static_cast<CThingCreatureBase&>(user);
    creature.SetCurrentAction(CCreatureAction_SheatheItemToInventory(creature, 0, 100));
}
