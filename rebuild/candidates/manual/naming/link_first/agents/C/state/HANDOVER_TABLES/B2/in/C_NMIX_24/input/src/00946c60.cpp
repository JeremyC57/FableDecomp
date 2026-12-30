// CIsCandleNeedingChanging::operator()(const CIntelligentPointer<CThing>& thing) const -- true for an object that is a candle (property bit 8, or bit 9 and a light component), not in limbo, with a free action point and none in use, whose light the state group wants changed
// Leaf: ??RCIsCandleNeedingChanging@@QBE_NABV?$CIntelligentPointer@VCThing@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00946C60, 224 bytes, `ret 4`. Callers: the find_if 0x00946D40 and 0x00946D80.
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50, CThingObject::GetProperties (virtual slot 48), CVectorMap::LowerBound const 0x004365B0 (PeekTC expanded, 0x2D), CTCUserActionPointBase::IsActionPointFree 0x007FEBF0 and
//   GetNumberOfActionPointsInUse 0x007FEC10, CAIStateGroup_LightHomeCandle::IsCandleInNeedOfChanging 0x00946730.
// Classes: the shared headers.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHINGOBJECT_STATGETTYPE
#define FABLE_RETAIL_CTHINGOBJECT_HASPROPERTY
#define FABLE_RETAIL_CTCUSERACTIONPOINTBASE
#define FABLE_RETAIL_CTCUSERACTIONPOINTBASE_ACTIONPOINTFREE_PASS26
#define FABLE_RETAIL_CTCUSERACTIONPOINTBASE_POINTSINUSE
#define FABLE_RETAIL_CAISTATEGROUP_LIGHTHOMECANDLE_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_LIGHTHOMECANDLE_REAL_PCANDLE
#define FABLE_RETAIL_CAISTATEGROUP_LIGHTHOMECANDLE_CANDLECALLS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CThingObject.h"
#include "engine/CThingAICreature.h"
#include "engine/CTCUserActionPointBase.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_LightHomeCandle.h"
#include "engine/CIsCandleNeedingChanging.h"

bool CIsCandleNeedingChanging::operator()(const CIntelligentPointer<CThing>& thing) const
{
    if (thing.Get() && thing->GetType() == CThingObject::StatGetType()) {
        const CThingObject& object = static_cast<const CThingObject&>(*thing);
        if ((object.HasProperty(8) || object.HasProperty(9) && thing->HasTC(TCI_LIGHT)) && !thing->IsInLimbo()) {
            const CTCSingleUserActionPoints* action_points;
            if (thing->PeekTC(TCI_SINGLE_USER_ACTION_POINTS, &action_points) && action_points->IsActionPointFree() && action_points->GetNumberOfActionPointsInUse() == 0)
                return HomeCandle->IsCandleInNeedOfChanging(*thing);
        }
    }
    return false;
}
