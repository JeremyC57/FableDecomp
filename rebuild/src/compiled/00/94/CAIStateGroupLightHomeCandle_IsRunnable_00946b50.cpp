// CAIStateGroup_LightHomeCandle::IsRunnable() -- refresh the candle to tend from the living home building, unless the building's sim definition has property bit 5 (a work candle is not asked for it); then runnable while that candle
//   is alive and needs changing
// Leaf: ?IsRunnable@CAIStateGroup_LightHomeCandle@@MAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00946B50, 252 bytes (+ int3 padding), slot 11 of the class table 0x0128BDBC.
// Callees: the own virtual slots 14 (GetBuilding 0x00946650) and 16 (IsWorkCandle 0x0090002C), CThingBuilding::PeekPSimDefinition 0x0082D2D0, GetCandleInBuildingNeedingChanging 0x00946AE0,
//   IsCandleInNeedOfChanging 0x00946730, CBaseIntelligentPointer's constructor / SetPItem / GetPItem / destructor 0x00A01B10 / 0x00A01B90 / 0x00A01B50 / 0x00A01C10.
// Classes: the shared headers.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGBUILDING
#define FABLE_RETAIL_CTHINGBUILDING_PEEKSIMDEF
#define FABLE_RETAIL_CSIMBUILDINGDEF
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_CREATURE_REFERENCE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CAISTATEGROUP_LIGHTHOMECANDLE_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_LIGHTHOMECANDLE_REAL_PCANDLE
#define FABLE_RETAIL_CAISTATEGROUP_LIGHTHOMECANDLE_CANDLECALLS
#include "fable_compiler.h"
#include "engine/CSimBuildingDef.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingBuilding.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_LightHomeCandle.h"

inline bool IS_THING_ALIVE(const CIntelligentPointer<CThing>& thing)
{
    if (thing.Get() != 0) {
        if (!thing->IsDead())
            return true;
    }
    return false;
}

bool CAIStateGroup_LightHomeCandle::IsRunnable()
{
    CThingBuilding* building = GetBuilding();
    if (building && !building->IsDead()) {
        if (!IsWorkCandle()) {
            CDefPointer<const CSimBuildingDef> def = building->PeekPSimDefinition();
            if (def.Get() && (def->Property & 0x20))
                return false;
        }
        PCandle = GetCandleInBuildingNeedingChanging(*building);
    }
    return IS_THING_ALIVE(PCandle) && IsCandleInNeedOfChanging(*PCandle);
}
