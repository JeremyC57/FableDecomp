// Leaf: ?OnActionUse@CTCCarriedActionUseShow@@UAEXAAVCThing@@@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCACTIONUSEBASE_VSLOTS
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CBONUSITEMDEF_VIRTUAL_MODEL
#define FABLE_RETAIL_CBONUSITEMDEF_STATGETTYPENAME
#define FABLE_RETAIL_CTCHEROSTATS_SERIALISE
#define FABLE_RETAIL_CTCHEROSTATS_APPLYBONUSITEMEFFECTS
#define FABLE_RETAIL_CDEFPOINTER_CBONUSITEMDEF_SETDYNAMICCAST_SIZE_BODY
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CREATURE_ACTION_COPY_LIFETIME
#define FABLE_RETAIL_CCREATUREACTION_SHOWITEMTOTHING_CTOR
#define FABLE_RETAIL_CTCTARGETINGBASE_OFTYPE
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CBonusItemDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCHeroStats.h"
#include "engine/CTCTargetingBase.h"
#include "engine/CTCInventoryItem.h"
#include "engine/CCreatureAction_ShowItemToThing.h"
#include "engine/CTCCarriedActionUseShow.h"

void CTCCarriedActionUseShow::OnActionUse(CThing& user)
{
    CTCCarriedActionUseBase::OnActionUse(user);
    ParentThing->SetAsGameStatePersisted(false);
    const CTCTargetingBase* targeting;
    if (user.PeekTC(&targeting) && targeting->IsTargetedThingOfType((ETargetingType)2) && targeting->IsTargetedThingInRange(2)) {
        CThingCreatureBase& creature = static_cast<CThingCreatureBase&>(user);
        creature.SetCurrentAction(CCreatureAction_ShowItemToThing(creature, *targeting->GetPTargetedThing(), GetParentThing()));
        CDefPointer<const CBonusItemDef> def;
        CTCHeroStats* stats;
        if (ParentThing->PeekBaseDef().GetSubDef(&def) && user.GetTC(&stats))
            stats->ApplyBonusItemEffects(*def);
        return;
    }
    CTCInventoryItem* item;
    if (ParentThing->GetTC(&item))
        item->ReturnToInventory();
}
