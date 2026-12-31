// CTCBoastingCrowdControl::Startup() -- when boasting is on and there are boasts: find the boasting area and the crowd marker of the hero's region, then spawn the crowd its renown allows
// Leaf: ?Startup@CTCBoastingCrowdControl@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00783850, 443 bytes.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGMARKER_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGVILLAGE_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_FIRSTTHING
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_FIRSTTHING_BODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_BESTTHING_BODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_BESTTHING_BODY_NULLTEST
#define FABLE_RETAIL_CTHINGCOMPARE_NEAREST_OUTOFLINE
#define FABLE_RETAIL_CTHINGCOMPARE_NEAREST_OUTOFLINE_BODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CTCBOASTINGCROWDCONTROL
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCHEROSTATS_SERIALISE
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CTCHEROSTATS_SELFSTATS
#define FABLE_RETAIL_CTCHEROSTATS_GETRENOWNLEVEL
#define FABLE_RETAIL_CQUESTMANAGER_PODIUM
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCAISCRATCHPAD_SCRIPT_FLAGS
#define FABLE_RETAIL_CTHINGFILTER_HASTC_OUTOFLINE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingMarker.h"
#include "engine/CThingVillage.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_HasTC.h"
#include "engine/CThingFilter_HasScriptName.h"
#include "engine/CThingFilter_None.h"
#include "engine/CThingCompare_Nearest.h"
#include "engine/CWorldMap.h"
#include "engine/CTCHeroStats.h"
#include "engine/CTCAIScratchpad.h"
#include "engine/CTBaseSingletonNoDefaultAlloc.h"
#include "engine/CTCBoastingCrowdControl.h"
namespace { extern CCharString BOASTING_CROWD_MARKER_SCRIPT_NAME; }   // 0x013BADEC
void CTCBoastingCrowdControl::Startup()
{
    if (!CTCAIScratchpad::BoastingEnabled)
        return;
    if (CTBaseSingletonNoDefaultAlloc<CQuestManager>::Get().GetBoasts().empty())
        return;
    const CThing* podium;
    if (!PeekThingSearchTools().GetPFirstThing(CThingFilter_HasTC(TCI_BOASTING_AREA), &podium))
        return;
    long heroMap = ParentThing->GetCurrentMapNumber();
    long heroRegion = GetWorldMap().GetRegionNumberMapIsIn(heroMap);
    if (GetWorldMap().GetRegionNumberMapIsIn(podium->GetCurrentMapNumber()) != heroRegion)
        return;
    const CThingMarker* marker;
    bool found = PeekThingSearchTools().GetPFirstThing(CThingFilter_HasScriptName(BOASTING_CROWD_MARKER_SCRIPT_NAME), &marker);
    if (!found)
        return;
    CThingVillage* village = 0;
    if (!PeekThingSearchTools().GetPBestThing(CThingFilter_None(), CThingCompare_Nearest(marker->GetPos()), &village))
        return;
    const CTCHeroStats* stats;
    ParentThing->PeekTC(CTCHeroStats::StatGetInterfaceType(), &stats);
    long max = stats->GetMaxBoastingCrowdForRenownLevel(stats->GetRenownLevel());
    if (max <= 0)
        return;
    if (CrowdSizesSuppressed) {
        max = (long)(max < 2 ? 1.0f : (float)max * 0.5f);
        CrowdSizesSuppressed = false;
    }
    bool spawned = false;
    for (long i = 0; i < max; ++i) {
        if (SpawnCrowdMember(*podium, *marker, *village))
            spawned = true;
    }
    if (spawned)
        Active = true;
}
