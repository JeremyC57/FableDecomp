// CTCStealth::GetVisibilityMultiplier() const -- how well the hero is seen: his lamp by the time of day, his skill and his clothes
// Leaf: ?GetVisibilityMultiplier@CTCStealth@@QBEMXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00747660.
// Callees: CTCBase::PeekWorld 0x00686A80, CGameTimeManager::IsDay 0x006BB2C0 and IsNightTime 0x006BB210, CTCHeroExperience::GetVisibilityMultiplier
//   0x006D6620, the const LowerBound of the interface map 0x004365B0 (PeekTC is expanded).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CSTEALTHDEF_SUBDEF
#define FABLE_RETAIL_CGAMETIMEMANAGER_FULL
#define FABLE_RETAIL_CLIGHTDEF
#define FABLE_RETAIL_CTCLIGHT_ACTIVE_PASS27
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCHEROSTATS_SERIALISE
#define FABLE_RETAIL_CTCHEROSTATS_GETVISIBILITYMULTIPLIER
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_CTCHEROEXPERIENCE_OUT_OF_LINE_MEMBERS
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CRGBColour.h"
#include "engine/CThing.h"
#include "engine/CTCLight.h"
#include "engine/CTCStealth.h"
#include "engine/CStealthDef.h"
#include "engine/CWorld.h"
#include "engine/CGameTimeManager.h"
#include "engine/CTCHeroExperience.h"
#include "engine/CTCHeroStats.h"

float CTCStealth::GetVisibilityMultiplier() const
{
    float multiplier = 1.0f;
    const CTCLight* light;
    if (ParentThing->PeekTC(TCI_LIGHT, &light) && light->IsActive()) {
        if (PeekWorld().PeekGameTimeManager().IsDay())
            multiplier = PDef->DayTimeLampVisibilityMultiplier;
        else if (PeekWorld().PeekGameTimeManager().IsNightTime())
            multiplier = PDef->NightTimeLampVisibilityMultiplier;
        else
            multiplier = (PDef->NightTimeLampVisibilityMultiplier + PDef->DayTimeLampVisibilityMultiplier) * 0.5f;
    }
    const CTCHeroExperience* experience;
    if (ParentThing->PeekTC(TCI_HERO_EXPERIENCE, &experience))
        multiplier *= experience->GetVisibilityMultiplier();
    const CTCHeroStats* stats;
    if (ParentThing->PeekTC(TCI_HERO_STATS, &stats))
        return multiplier * stats->GetVisibilityMultiplier();
    return multiplier;
}
