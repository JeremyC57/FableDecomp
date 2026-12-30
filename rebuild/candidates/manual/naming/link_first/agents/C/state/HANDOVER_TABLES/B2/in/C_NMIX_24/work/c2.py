B='SCRATCH/lanes/CD2/x24/'
t=open(B+'src/00946730.cpp').read(); AI=t[t.index('#define FABLE_RETAIL_CCHARSTRING'):t.index('#define FABLE_RETAIL_CTCLIGHT_ACTIVE')]
LH=t[t.index('#define FABLE_RETAIL_CAISTATEGROUP_LIGHTHOMECANDLE_VIRTUAL_MODEL'):t.index('#include')]
open(B+'src/00946c60.cpp','w').write('''// CIsCandleNeedingChanging::operator()(const CIntelligentPointer<CThing>& thing) const -- true for an object that is a candle (property bit 8, or bit 9 and a light component), not in limbo, with a free action point and none in use, whose light the state group wants changed
// Leaf: ??RCIsCandleNeedingChanging@@QBE_NABV?$CIntelligentPointer@VCThing@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00946C60, 224 bytes, `ret 4`. Callers: the find_if 0x00946D40 and 0x00946D80.
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50, CThingObject::GetProperties (virtual slot 48), CVectorMap::LowerBound const 0x004365B0 (PeekTC expanded, 0x2D), CTCUserActionPointBase::IsActionPointFree 0x007FEBF0 and
//   GetNumberOfActionPointsInUse 0x007FEC10, CAIStateGroup_LightHomeCandle::IsCandleInNeedOfChanging 0x00946730.
// Classes: the shared headers.
'''+AI+'''#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHINGOBJECT_STATGETTYPE
#define FABLE_RETAIL_CTHINGOBJECT_HASPROPERTY
#define FABLE_RETAIL_CTCUSERACTIONPOINTBASE
#define FABLE_RETAIL_CTCUSERACTIONPOINTBASE_ACTIONPOINTFREE_PASS26
#define FABLE_RETAIL_CTCUSERACTIONPOINTBASE_POINTSINUSE
'''+LH+'''#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CThingObject.h"
#include "engine/CThingAICreature.h"
#include "engine/CTCUserActionPointBase.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_LightHomeCandle.h"
#include "engine/CIsCandleNeedingChanging.h"

inline bool IsCandle(const CThingObject& object)
{
    return object.HasProperty(8) || object.HasProperty(9) && object.HasTC(TCI_LIGHT);
}

bool CIsCandleNeedingChanging::operator()(const CIntelligentPointer<CThing>& thing) const
{
    if (thing.Get() && thing->GetType() == CThingObject::StatGetType() && IsCandle(static_cast<const CThingObject&>(*thing)) && !thing->IsInLimbo()) {
        const CTCSingleUserActionPoints* action_points;
        if (thing->PeekTC(TCI_SINGLE_USER_ACTION_POINTS, &action_points) && action_points->IsActionPointFree() && action_points->GetNumberOfActionPointsInUse() == 0)
            return HomeCandle->IsCandleInNeedOfChanging(*thing);
    }
    return false;
}
''')
open(B+'src/00946850.cpp','w').write('''// CAIStateGroup_LightHomeCandle::Update() -- takes a free action point of the candle, walks to it, looks at the candle, uses it, gives the point back, forgets the candle and ends; stops early as soon as the candle needs no change any more
// Leaf: ?Update@CAIStateGroup_LightHomeCandle@@MAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00946850, 653 bytes (+ int3 padding), slot 12 of the class table 0x0128BDBC.
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50 and its destructor 0x00A01C10, CVectorMap::LowerBound 0x0040F020 (GetTC expanded, 0x2D), CTCUserActionPointBase::GetNumberOfActionPointsInUse 0x007FEC10, GetFreeActionPoint 0x007FEDE0 and
//   SetActionPointAsFree 0x007FEF40, IsCandleInNeedOfChanging 0x00946730, AIAction_MoveToPos 0x0097EC00, AIAction_LookAtPos 0x0097D580 and AIAction_PerformActionAndWait 0x0097DB70, CThing::GetPos 0x004C73D0, CCreatureAction_UseObject's
//   constructor 0x0069F230 and destructor 0x006290E0, CIntelligentPointer<CThing>(CThing*) 0x004A96F0 and operator= 0x004A9760, Terminate 0x008FCF40.
// Shape: one bool takes the answer of GetTC and later the mark of arrival; without the component the out word is read as it stands.
// Classes: the shared headers.
'''+AI+'''#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_OUTOFLINE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCREATUREACTION_USEOBJECT
#define FABLE_RETAIL_CTCUSERACTIONPOINTBASE
#define FABLE_RETAIL_CTCUSERACTIONPOINTBASE_POINTSINUSE
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEALACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION
#define FABLE_RETAIL_CAIBRAIN_CREATURE_REFERENCE
'''+LH+'''#include "engine/fable_ai_action_enums.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"
#include "engine/CThingAICreature.h"
#include "engine/CTCUserActionPointBase.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_LightHomeCandle.h"
#include "engine/CCreatureAction_UseObject.h"

void CAIStateGroup_LightHomeCandle::Update()
{
    if (PCandle.Get() == 0) {
        Terminate();
        return;
    }
    CTCSingleUserActionPoints* points;
    bool arrived = PCandle->GetTC(TCI_SINGLE_USER_ACTION_POINTS, &points);
    if (points->GetNumberOfActionPointsInUse() != 0 || !IsCandleInNeedOfChanging(*PCandle)) {
        Terminate();
        return;
    }
    long index;
    C3DVector pos;
    CRightHandedSet orientation;
    if (!points->GetFreeActionPoint(GetCreature(), pos, orientation, index)) {
        Terminate();
        return;
    }
    EAIActionReturn result;
    do {
        if (PCandle.Get() == 0 || !IsCandleInNeedOfChanging(*PCandle)) {
            points->SetActionPointAsFree(index);
            Terminate();
            return;
        }
        result = AIAction_MoveToPos(AI_ACTION_REPEAT_X, pos, arrived, MOVEMENT_X, true, true, 0, true, 0.0f);
    } while (result == AI_RET_RUNNING);
    if (result != AI_RET_DONE || PCandle.Get() == 0 || !IsCandleInNeedOfChanging(*PCandle)) {
        points->SetActionPointAsFree(index);
        Terminate();
        return;
    }
    C3DVector candle_pos = PCandle->GetPos();
    do {
        if (PCandle.Get() == 0 || !IsCandleInNeedOfChanging(*PCandle)) {
            points->SetActionPointAsFree(index);
            Terminate();
            return;
        }
        result = AIAction_LookAtPos(AI_ACTION_REPEAT_X, candle_pos, 0x11, 0.0027777f);
    } while (result == AI_RET_RUNNING);
    if (result != AI_RET_DONE || PCandle.Get() == 0 || !IsCandleInNeedOfChanging(*PCandle)) {
        points->SetActionPointAsFree(index);
        return;
    }
    AIAction_PerformActionAndWait(CCreatureAction_UseObject(GetCreature(), *PCandle, false), false);
    points->SetActionPointAsFree(index);
    {
        CIntelligentPointer<CThing> none(0);
        PCandle = none;
    }
    Terminate();
}
''')
