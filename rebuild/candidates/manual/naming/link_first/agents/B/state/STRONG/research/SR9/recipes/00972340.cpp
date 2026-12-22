// Leaf: ?HasHitsCausedRush@CAIStateGroup_JackOfBladesStage1@@IAE_NXZ
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CJACKOFBLADESBATTLEDEF_TYPENAME_PASS26
#define FABLE_RETAIL_JACK_STAGE1_HASHITSCAUSEDRUSH
#define FABLE_RETAIL_CTCBOSS_GENERICCOUNTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUP_JACKOFBLADESBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CJackOfBladesBattleDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CTCBoss.h"
#include "engine/CAIStateGroup_JackOfBladesStage1.h"

bool CAIStateGroup_JackOfBladesStage1::HasHitsCausedRush()
{
    CTCBoss* boss;
    GetCreature().GetTC(&boss);
    CDefPointer<const CJackOfBladesBattleDef> def;
    GetCreature().PeekBaseDef().GetSubDef(&def);
    if (def->NumGetHitsBeforeRush == 0)
        return false;
    return boss->GetGenericCounter() == def->NumGetHitsBeforeRush;
}
