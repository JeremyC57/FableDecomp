// Leaf: ?GetTankardName@CTCTavernTable@@QAE?AVCCharString@@XZ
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
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTAVERNTABLEDEF
#define FABLE_RETAIL_CTCTAVERNTABLE_FULL_LAYOUT
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTavernTableDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CTCTavernTable.h"

CCharString CTCTavernTable::GetTankardName()
{
    CDefPointer<const CTavernTableDef> def;
    ParentThing->PeekBaseDef().GetSubDef(&def);
    return def->HighQualityTankards ? CCharString("OBJECT_TG_TANKARD_01") : CCharString("OBJECT_VILLAGE_TAVERN_TANKARD");
}
