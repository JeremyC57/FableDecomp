// Leaf: ?OnActionUse@CTCCarriedActionUseFish@@UAEXAAVCThing@@@Z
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
#define FABLE_RETAIL_CCREATUREACTION_USEWALLMOUNT_CLASS
#define FABLE_RETAIL_CCREATUREACTION_USEWALLMOUNT_IMPLICIT_DTOR
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CBonusItemDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCHeroStats.h"
#include "engine/CCreatureAction_UseWallMount.h"
#include "engine/CTCCarriedActionUseFish.h"

void CTCCarriedActionUseFish::OnActionUse(CThing& user)
{
    CTCCarriedActionUseBase::OnActionUse(user);
    if (IsWallMountTargeted(user)) {
        CThingCreatureBase* creature = static_cast<CThingCreatureBase*>(&user);
        if (creature && !creature->IsDead())
            creature->SetCurrentAction(CCreatureAction_UseWallMount(*creature, GetParentThing()));
    } else {
        CDefPointer<const CBonusItemDef> def;
        CTCHeroStats* stats;
        if (ParentThing->PeekBaseDef().GetSubDef(&def) && user.GetTC(&stats))
            stats->ApplyBonusItemEffects(*def);
        ParentThing->Kill(true);
    }
}
