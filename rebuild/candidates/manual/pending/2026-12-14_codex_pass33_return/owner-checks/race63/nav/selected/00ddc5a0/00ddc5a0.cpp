// Leaf: ?GetParentScript@CPrisonRaceStartingGuard@CQ_PrisonRaceScript@NScript@@UBEPAVCScriptBase@@XZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CQ_PRISONRACESCRIPT_MAIN
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CQ_PrisonRaceScript.h"

CScriptBase* NScript::CQ_PrisonRaceScript::CPrisonRaceStartingGuard::GetParentScript() const
{
    return &ParentClass;
}
