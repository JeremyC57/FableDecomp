// CAIStateGroup_GoToPub::FreeBarPoint() -- hand the bar point this creature was using back to the bar.
// Leaf: ?FreeBarPoint@CAIStateGroup_GoToPub@@IAEXXZ
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00949320, length 93 bytes.
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (the bar pointer at +0x1c), CVectorMap::LowerBound @
// 0x0040F020 (the inlined interface lookup, type 0xB9 = bit 25 of the bitset dword at +0x34), then the bar
// component's CTCTavernBar::FreeSlot(long) @ 0x007BA4F0, which takes the point index; the index at +0x74 is reset to -1.
//
// Shape: the component pointer is an UNINITIALISED local filled by the inlined GetInterface: on the hit path it
// is the lookup result in eax, on the miss path retail reads the never-written slot (`mov eax,[esp+4]`, shared
// with the key temporary of the hit path -- nested-scope locals share one frame slot). The frame is one
// `push ecx`. The class comes from engine/CAIStateGroup_GoToPub.h.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEALACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION
#define FABLE_RETAIL_CAISTATEGROUP_GOTOPUB
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_CREATURE_REFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ANIMATION
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CAISTATEGROUP_GOTOPUB_BARPOINT_DECLS
#define FABLE_RETAIL_CTCTAVERNBAR_FREESLOT_DECL
#define FABLE_RETAIL_STLP_VECTOR
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/CCountedPointer.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingObject.h"
#include "engine/CThingBuilding.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIStateGroup_GoToPub.h"
#include "engine/CAIBrain.h"
#include "engine/ThingAlive.h"
#include "engine/CTCTavernBar.h"

void CAIStateGroup_GoToPub::FreeBarPoint()
{
    CTCTavernBar* pBarPoints;
    PBar.Get()->GetTC(TCI_TAVERN_BAR, &pBarPoints);
    pBarPoints->FreeSlot(BarActionPointIndex);
    BarActionPointIndex = -1;
}
