// CTCVillage::PlayerCanApologiseForCurrentCrimes(long seconds) -- false while the last apology is under 450 frames old; otherwise true unless one of the hero's crimes against this village cannot be apologised for or is older than the given number of seconds
// Leaf: ?PlayerCanApologiseForCurrentCrimes@CTCVillage@@QAE_NJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0065A686, 291 bytes (`ret 4`, `leave`): frame-pointer size TU, as the landed sibling
//   GetRegionLeavingDurationForCurrentCrimes 0x0065A5BB.
// Layout: retail CTCVillage PlayersCrimes +0x64, LastFrameApologised +0xD8 (PDB +0x164); COpinionDeed::FrameHappened +0x14; COpinionDeedEffectsDef::CrimeSeverity
//   +0x7C (PDB +0x84; bit 3 = can be apologised for).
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
#define FABLE_RETAIL_CTCVILLAGE_CANAPOLOGISE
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
#include "engine/CDefPointer.h"
#include "engine/CTCHeroStats.h"
#include "engine/CTCHeroOpinionDeedLog.h"
#include "engine/COpinionDeed.h"
#include "engine/COpinionDeedEffectsDef.h"
#include "engine/CTCVillage.h"
#pragma optimize("s", on)

bool CTCVillage::PlayerCanApologiseForCurrentCrimes(long seconds)
{
    if (LastFrameApologised != 0 && GetWorld().GetFrame() - LastFrameApologised < 450)
        return false;
    CThingPlayerCreature* hero = CMainGameComponent::Get()->PeekWorld().PeekMyPlayer()->GetPControlledCreature();
    if (hero) {
        CTCHeroOpinionDeedLog* deed_log;
        hero->GetTC(&deed_log);
        long now = CWorld::GetFrame();
        std::set<long>::iterator end = PlayersCrimes.end();
        for (std::set<long>::iterator it = PlayersCrimes.begin(); it != end; ++it) {
            const COpinionDeed* deed = deed_log->GetDeedFromHandle(*it);
            if (deed) {
                if (!deed_log->PeekPDeedEffectsDef(deed->DeedType)->CanApologise || now - deed->FrameHappened > CMainGameComponent::GetConstantFPS() * seconds)
                    return false;
            }
        }
    }
    return true;
}
