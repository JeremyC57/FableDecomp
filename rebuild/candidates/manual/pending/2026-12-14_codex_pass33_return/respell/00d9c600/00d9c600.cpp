// Leaf: ?GetParentScript@COrchardFarmFarmer@CQ_HobbeToothContestScript@NScript@@UBEPAVCScriptBase@@XZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CQ_HOBBETOOTHCONTESTSCRIPT_ORCHARD_FARMER
#include "engine/CQ_HobbeToothContestScript.h"

CScriptBase* NScript::CQ_HobbeToothContestScript::COrchardFarmFarmer::GetParentScript() const
{
    return &ParentClass;
}
