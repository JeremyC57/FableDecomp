// Leaf: ?GetParentScript@CFH_Villager@CQ_FireHeartScript@NScript@@UBEPAVCScriptBase@@XZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_SCRIPT_MOVE_ENUM
#define FABLE_RETAIL_FIREHEART_VILLAGER_PASS33
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CQ_FireHeartScript.h"

CScriptBase* NScript::CQ_FireHeartScript::CFH_Villager::GetParentScript() const
{
    return &ParentClass;
}
