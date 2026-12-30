// CTCVillage::GetNormalisedTimeLeftOnFines() -- for the village region's fines: the longest time left, in frames, before a guard forgets one of the hero's recorded crimes, as a fraction of that crime's knowledge life (0 when the region has no fines)
// Leaf: ?GetNormalisedTimeLeftOnFines@CTCVillage@@QAEMXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0065A28F, length 397 bytes (`leave`, plain `ret`): frame-pointer size TU, as the landed sibling
//   GetRegionLeavingDurationForCurrentCrimes 0x0065A5BB. FableWin.pdb has the body in tc_village.cpp (the statement and declaration order here follow its line records).
// Layout: retail CTCVillage PlayersCrimes +0x64 and FramePlayerLastSeenByGuard +0x80; CRegionDef::UseCrimes +0x9D; COpinionDeedEffectsDef::KnowledgeLifeInSeconds +0x3C.
// Shape: a null def returns 0; the last-seen frame is read after the GetWorld() call and before the call of the static GetFrame(); the
//   position is read through GetParentThing(): with the member ParentThing named directly the registers edi and ebx change places (23 bytes differ, same length).
#include "fable_compiler.h"
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_TRADE_COMPONENT_QUERY_PASS33
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_WORLD
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CREGION
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCHEROSTATS_SERIALISE
#define FABLE_RETAIL_CTCHEROOPINIONDEEDLOG
#define FABLE_RETAIL_CTCHEROOPINIONDEEDLOG_DEEDS
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_CTCVILLAGE_MIRROREDCRIMES
#define FABLE_RETAIL_CTCVILLAGE_TIMELEFTONFINES
#define FABLE_RETAIL_CREGION_PREGIONDEF
#define FABLE_RETAIL_CTCVILLAGE_LIMBO
#define FABLE_RETAIL_DEED_FRAME_PASS29
#define FABLE_RETAIL_CTCBASE_COMPONENT
#define FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CMainGameComponent.h"
#include "engine/CWorld.h"
#include "engine/CPlayer.h"
#include "engine/CWorldMap.h"
#include "engine/CRegion.h"
#include "engine/CRegionDef.h"
#include "engine/CDefPointer.h"
#include "engine/CTCHeroStats.h"
#include "engine/CTCHeroOpinionDeedLog.h"
#include "engine/COpinionDeed.h"
#include "engine/COpinionDeedEffectsDef.h"
#include "engine/CTCVillage.h"
#pragma optimize("s", on)

float CTCVillage::GetNormalisedTimeLeftOnFines()
{
    CRegion& region = GetWorldMap().GetRegion(GetWorldMap().GetRegionNumberMapIsIn(GetWorldMap().GetMapNumberAt(GetParentThing().GetPos())));
    CDefPointer<const CRegionDef> def = region.GetPRegionDef();
    if (def.IsNull() || !def->UseCrimes)
        return 0.0f;
    long life = 1;
    long longest = 0;
    CThingPlayerCreature* hero = CMainGameComponent::Get()->PeekWorld().PeekMyPlayer()->GetPControlledCreature();
    if (hero) {
        CTCHeroOpinionDeedLog* deed_log;
        hero->GetTC(&deed_log);
        std::set<long>::iterator end = PlayersCrimes.end();
        for (std::set<long>::iterator it = PlayersCrimes.begin(); it != end; ++it) {
            const COpinionDeed* deed = deed_log->GetDeedFromHandle(*it);
            if (deed) {
                CDefPointer<const COpinionDeedEffectsDef> effects = deed_log->PeekPDeedEffectsDef(deed->DeedType);
                long knowledge = effects->KnowledgeLifeInSeconds * PeekComponent().GetConstantFPS();
                long left = GetFramePlayerLastSeenByGuard() + knowledge - GetWorld().GetFrame();
                if (left >= longest) {
                    life = knowledge;
                    longest = left;
                }
            }
        }
    }
    return (float)longest / life;
}
