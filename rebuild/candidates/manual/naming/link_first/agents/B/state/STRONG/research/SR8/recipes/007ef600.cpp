// Leaf: ?OnActionUse@CTCActionUseActivateQuest@@UAEXAAVCThing@@@Z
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
#define FABLE_RETAIL_CTCACTIONUSEACTIVATEQUEST_ONACTIONUSE
#define FABLE_RETAIL_CACTIVATEQUESTDEF
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CCREATUREACTION_ACTIVATEQUEST
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CActivateQuestDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_ActivateQuest.h"
#include "engine/CTCActionUseActivateQuest.h"

void CTCActionUseActivateQuest::OnActionUse(CThing& user)
{
    CTCActionUseBase::OnActionUse(user);
    CThingCreatureBase* creature = static_cast<CThingCreatureBase*>(&user);
    CDefPointer<const CActivateQuestDef> def;
    ParentThing->PeekBaseDef().GetSubDef(&def);
    if (def.Get()) {
        if (creature && !creature->IsDead()) {
            CCharString script_name = def->ScriptName.GetString();
            CThing* object = ParentThing;
            creature->SetCurrentAction(CCreatureAction_ActivateQuest(*creature, object, script_name, def->LoadResources));
        }
    }
}
