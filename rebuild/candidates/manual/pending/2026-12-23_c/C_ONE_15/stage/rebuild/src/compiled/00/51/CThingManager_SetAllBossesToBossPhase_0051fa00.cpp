// CThingManager::SetAllBossesToBossPhase(CThingManager& thing_manager, const vector<CGenericVar>& params) -- script command: move every scan-visible boss creature to the boss phase given in params[0]
// Leaf: ?SetAllBossesToBossPhase@CThingManager@@CIXAAV1@ABV?$vector@VCGenericVar@@V?$allocator@VCGenericVar@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0051FA00, 193 bytes.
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
#define FABLE_RETAIL_CTHINGFILTER_HASTC_OUTOFLINE
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETWORLD
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY_EGOD
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CGENERICVAR_PASS27
#define FABLE_RETAIL_CGENERICVAR_GETSLONG_ONE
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
void __fastcall CThingManager::SetAllBossesToBossPhase(CThingManager& thing_manager, const std::vector<CGenericVar>& params)
{
    long phase = params[0].GetSLONG();
    std::vector<CThingAICreature*> creatures;
    CMainGameComponent::Get()->GetWorld().GetThingSearchTools().GetAllThings<CThingAICreature>(
        CFilter_Bind2<CThingFilter_None, CThingFilter_HasTC>(CThingFilter_None(), CThingFilter_HasTC(CTCBoss::StatGetInterfaceType())), creatures);
    for (std::vector<CThingAICreature*>::iterator it = creatures.begin(); it != creatures.end(); ++it) {
        CTCBoss* ptc_boss;
        (*it)->GetTC(&ptc_boss);
        ptc_boss->SetNextBossPhase(phase, false);
    }
}
