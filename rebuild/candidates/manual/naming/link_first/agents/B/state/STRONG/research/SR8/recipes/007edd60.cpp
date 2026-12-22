// Leaf: ?OnActionUse@CTCCarriedActionUsePotion@@UAEXAAVCThing@@@Z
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
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_CDEFPOINTER_CBONUSITEMDEF_SETDYNAMICCAST_SIZE_BODY
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CBonusItemDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CTCHeroStats.h"
#include "engine/CTCCarriedActionUsePotion.h"

void CTCCarriedActionUsePotion::OnActionUse(CThing& user)
{
    CTCCarriedActionUseBase::OnActionUse(user);
    CDefPointer<const CBonusItemDef> def;
    if (ParentThing->PeekBaseDef().GetSubDef(&def)) {
        CTCHeroStats* stats;
        if (user.GetTC(&stats))
            stats->ApplyBonusItemEffects(*def);
    }
    ParentThing->Kill(true);
}
