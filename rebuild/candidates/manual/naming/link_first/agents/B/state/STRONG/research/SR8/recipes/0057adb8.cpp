// Leaf: ?ResetTrainingStatus@CTCHeroStats@@QAEXXZ
#pragma optimize("s", on)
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
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CHERODEF_VIRTUAL_MODEL
#define FABLE_RETAIL_CHERODEF_TYPENAME
#define FABLE_RETAIL_CTHING_HASBASEDEF
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCHEROSTATS_SERIALISE
#define FABLE_RETAIL_CTCHEROSTATS_PERSONALITY
#define FABLE_RETAIL_CTCHEROSTATS_SELFSTATS
#define FABLE_RETAIL_STLP_VECTOR
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CHeroDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CTCHeroStats.h"

void CTCHeroStats::ResetTrainingStatus()
{
    CDefPointer<const CHeroDef> heroDef;
    if (ParentThing->HasBaseDef()) {
        if (ParentThing->PeekBaseDef().GetSubDef(&heroDef))
            TrainingStatus = heroDef->DefaultHeroTrainingStatus;
    }
}
