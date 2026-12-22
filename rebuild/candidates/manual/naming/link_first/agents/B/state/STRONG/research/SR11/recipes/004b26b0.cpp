// Leaf: ?AttachExistingScriptedEntitiesToScript@CQuestManager@@QAEXAAVCScriptBase@@@Z
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETSCRIPTNAME
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY_EGOD
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_LOADGAMESTATE
#define FABLE_RETAIL_CQUESTMANAGER_ATTACHENTITIES
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CWORLD
#include "fable_compiler.h"
#include "engine/CBaseClass.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_HasAnyScriptName.h"
#include "engine/CWorld.h"
#include "engine/CScriptThing.h"
#include "engine/CScriptBase.h"
#include "engine/CQuestManager.h"
inline CScriptThing::~CScriptThing() { }

void CQuestManager::AttachExistingScriptedEntitiesToScript(CScriptBase& script)
{
    std::list<CThing*> things;
    World->GetThingSearchTools().GetAllThings<CThing>(CThingFilter_HasAnyScriptName(), things);
    for (std::list<CThing*>::iterator it = things.begin(); it != things.end(); ++it) {
        CThing* pthing = *it;
        if (script.IsEntityScriptBound(pthing->GetScriptName())) {
            CScriptThing script_thing = pthing->GetScriptThing();
            script.OnScriptedEntityActivated(pthing->GetUniqueID(), script_thing);
        }
    }
}
