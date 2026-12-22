// Leaf: ?OnActionUse@CTCCarriedActionUseAbility@@UAEXAAVCThing@@@Z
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
#define FABLE_RETAIL_CTCACTIONUSEBASE_VSLOTS
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_CABILITYDEF_SUBDEF
#define FABLE_RETAIL_CABILITYDEF_STATGETTYPENAME
#define FABLE_RETAIL_CTCINVENTORYABILITIES
#define FABLE_RETAIL_CTCINVENTORYABILITIES_MAGIC
#define FABLE_RETAIL_CTCINVENTORYABILITIES_ONSPECIALABILITYBUTTONPRESSED
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CABILITYDEF_SIZE_BODY
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/_quarantine/CAbilityDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CTCInventoryAbilities.h"
#include "engine/CTCInventoryItem.h"
#include "engine/CTCCarriedActionUseAbility.h"

void CTCCarriedActionUseAbility::OnActionUse(CThing& user)
{
    CTCCarriedActionUseBase::OnActionUse(user);
    CTCInventoryAbilities* abilities;
    if (user.GetTC(&abilities)) {
        CDefPointer<const CAbilityDef> def;
        if (ParentThing->PeekBaseDef().GetSubDef(&def))
            abilities->OnSpecialAbilityUsed((EHeroAbility)def->Ability, true);
    }
    CTCInventoryItem* item;
    if (ParentThing->GetTC(&item))
        item->ReturnToInventory();
}
