// CAIStateGroup_LightHomeCandle::Update() -- takes a free action point of the candle, walks to it, looks at the candle, uses it, gives the point back, forgets the candle and ends; stops early as soon as the candle needs no change any more
// Leaf: ?Update@CAIStateGroup_LightHomeCandle@@MAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00946850, 653 bytes (+ int3 padding), slot 12 of the class table 0x0128BDBC.
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50 and its destructor 0x00A01C10, CVectorMap::LowerBound 0x0040F020 (GetTC expanded, 0x2D), CTCUserActionPointBase::GetNumberOfActionPointsInUse 0x007FEC10, GetFreeActionPoint 0x007FEDE0 and
//   SetActionPointAsFree 0x007FEF40, IsCandleInNeedOfChanging 0x00946730, AIAction_MoveToPos 0x0097EC00, AIAction_LookAtPos 0x0097D580 and AIAction_PerformActionAndWait 0x0097DB70, CThing::GetPos 0x004C73D0, CCreatureAction_UseObject's
//   constructor 0x0069F230 and destructor 0x006290E0, CIntelligentPointer<CThing>(CThing*) 0x004A96F0 and operator= 0x004A9760, Terminate 0x008FCF40.
// Shape: without the component the out word is read as it stands. The mark of arrival belongs to one round of the walk; nobody reads it.
// Classes: the shared headers.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_HASTC_MATERIALISED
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
#define FABLE_RETAIL_CAISTATEGROUP_LIGHTHOMECANDLE_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_LIGHTHOMECANDLE_REAL_PCANDLE
#define FABLE_RETAIL_CAISTATEGROUP_LIGHTHOMECANDLE_CANDLECALLS
#include "engine/fable_ai_action_enums.h"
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
    PCandle->GetTC(TCI_SINGLE_USER_ACTION_POINTS, &points);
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
        bool arrived;
        result = AIAction_MoveToPos(ACTION_REPEAT_CALLBACK, pos, arrived, AI_MOVEMENT_WALKING, true, true, 0, true, 0.0f);
    } while (result == AI_ACTION_IN_PROGRESS);
    if (result != AI_ACTION_FINISHED || PCandle.Get() == 0 || !IsCandleInNeedOfChanging(*PCandle)) {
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
        result = AIAction_LookAtPos(ACTION_REPEAT_CALLBACK, candle_pos, 0x11, 0.0027777f);
    } while (result == AI_ACTION_IN_PROGRESS);
    if (result != AI_ACTION_FINISHED || PCandle.Get() == 0 || !IsCandleInNeedOfChanging(*PCandle)) {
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
