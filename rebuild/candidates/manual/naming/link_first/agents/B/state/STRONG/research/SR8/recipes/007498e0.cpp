// Leaf: ?OnCreate@CTCNoise@@UAEXXZ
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
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_HEARING
#define FABLE_RETAIL_CTHINGNOISEDEF_VIRTUAL_MODEL
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE_COMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETCONSTANTFPS
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CTCNOISEDEF_IMPLICIT_ASSIGN
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTCNoiseDef.h"
#include "engine/CThingNoiseDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CMainGameComponent.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CTCNoise.h"

void CTCNoise::OnCreate()
{
    CDefPointer<const CThingNoiseDef> def;
    GetDefinitionManager().GetDef(ParentThing->GetDefGlobalIndex(), &def);
    Definition = def->Noise;
    DistanceCanBeHeardFrom = Definition.DistanceCanBeHeardFrom;
    switch (Definition.Type) {
    case 0:
        LifeTimer = (long)(Definition.LifeTime * (float)PeekComponent().GetConstantFPS() + 5.0f);
        break;
    case 1:
        LifeTimer = 5;
        break;
    }
}
