// CTCPerceiveThing::GetExtendedSightRadius() -- ExtendedSightRadius scaled by the def's day-time / night-time visibility multiplier (their average at dusk and dawn)
// Retail: Fable.exe (TLC, VC7.1) @ 0x00744950, 81 bytes (the 0x007448F0 twin scales SightRadius +0x40).
// Callees: 0x00686A80 (this-ignoring member returning g_pMainGameComponent->+0x24, the world; manifest "CViewBase::GetDisplayEngine",
//   propagated), CGameTimeManager::IsDay @ 0x006BB2C0 and ::IsNightTime @ 0x006BB210 on the world's +0x1c. 0x0122F59C = 0.5f.
// Layout: engine/CTCPerceiveThing.h (ExtendedSightRadius +0x44, PDef_Object +0x34) and engine/CPerceivedThingDef.h
//   (DayTimeVisibilityMultiplier +0x48, NightTimeVisibilityMultiplier +0x4c).
// Shape: the inline visibility multiplier (landed standalone at 0x00744580) times the radius, multiplier loaded first; each
//   arm returns on its own (`fmul [esi+0x44] ; pop esi ; ret` three times).
// Leaf: ?GetExtendedSightRadius@CTCPerceiveThing@@QBEMXZ
// NF545 (2026-11-30; item 1, NF542 screen score 2, port_onto_header R522-7): was ?GetExtendedSightRadius@CTCPerceiveThing_Methods@@QBEMXZ
//   (the row-local _Methods carrier over a CTCBase / layout pair, with local CWorld / CGameTimeManager views and a row-carried
//   visibility multiplier); now defined on the real class of engine/CTCPerceiveThing.h in the form of its landed twin GetSightRadius
//   0x007448F0 (FABLE_RETAIL_CTCPERCEIVETHING_TIMEVISIBILITY_INLINE: the header's inline GetTimeBasedVisibilityMultiplier, PDef +0x34).
#define FABLE_RETAIL_HEARING
#define FABLE_RETAIL_CTCPERCEIVETHING_SMELL
#define FABLE_RETAIL_CTCPERCEIVETHING_TIMEVISIBILITY_INLINE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CGAMETIMEMANAGER_FULL
#include "engine/CTCPerceiveThing.h"

float CTCPerceiveThing::GetExtendedSightRadius() const
{
    return GetTimeBasedVisibilityMultiplier() * ExtendedSightRadius;
}
