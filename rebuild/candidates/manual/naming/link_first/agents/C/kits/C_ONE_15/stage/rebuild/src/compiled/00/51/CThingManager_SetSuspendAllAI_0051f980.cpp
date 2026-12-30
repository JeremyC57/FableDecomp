// CThingManager::SetSuspendAllAI(CThingManager& thing_manager, const vector<CGenericVar>& params) -- script command: suspend or resume the AI of every scan-visible AI creature (params[0] is the bool)
// Leaf: ?SetSuspendAllAI@CThingManager@@CIXAAV1@ABV?$vector@VCGenericVar@@V?$allocator@VCGenericVar@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0051F980, 120 bytes.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGAICREATURE_DRAINED
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETWORLD
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY_EGOD
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CGENERICVAR_PASS27
#define FABLE_RETAIL_CGENERICVAR_GETBOOL
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTHINGMANAGER
#define FABLE_RETAIL_CTHINGMANAGER_SCRIPTCOMMANDS_ONE
#include "engine/CThingAICreature.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_None.h"
#include "engine/CThingFilter_HasTC.h"
#include "engine/CFilter_Bind2.h"
#include "engine/CTCBoss.h"
#include "engine/CGenericVar.h"
#include "engine/CWorld.h"
#include "engine/CMainGameComponent.h"
#include "engine/CThingManager.h"
void __fastcall CThingManager::SetSuspendAllAI(CThingManager& thing_manager, const std::vector<CGenericVar>& params)
{
    bool suspend = params[0].GetBool();
    std::vector<CThingAICreature*> creatures;
    CMainGameComponent::Get()->GetWorld().GetThingSearchTools().GetAllThings<CThingAICreature>(CThingFilter_None(), creatures);
    for (std::vector<CThingAICreature*>::iterator it = creatures.begin(); it != creatures.end(); ++it)
        (*it)->SuspendAI(suspend, 0);
}
