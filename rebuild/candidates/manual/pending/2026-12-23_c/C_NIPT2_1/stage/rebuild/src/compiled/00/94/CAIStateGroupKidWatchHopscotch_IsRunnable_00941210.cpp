// CAIStateGroup_KidWatchHopscotch::IsRunnable() -- update the fatigue flag from the activation rate (tired above 3 per minute, rested below 2.5), then, if not fatigued, find the nearest hopscotch board and cache its centre and radius
// Leaf: ?IsRunnable@CAIStateGroup_KidWatchHopscotch@@MAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00941210, length 417 bytes (+ int3 padding).
// Callees: CWorld::GetFrame @ 0x0049D870 (static, twice), CThingPhysical::PeekPos @ 0x006A4D00, CAIStateGroupBase::PeekThingSearchTools @ 0x008FD000,
// CThingSearchTools::GetPBestThing<CIsHopscotchBoard, CThingCompare_Nearest, CThingObject> @ 0x00941450 (this TU),
// CBaseIntelligentPointer ctor @ 0x00A01B10 / SetPItem @ 0x00A01B90 / GetPItem @ 0x00A01B50 / dtor @ 0x00A01C10,
// CVectorMap::LowerBound const @ 0x004365B0 (the expanded PeekTC), CTCPhysicsBase::GetPhysicsMeshInfo (slot 93, +0x174), CThing::GetPos @ 0x004C73D0.
// Globals: 2.5f @ 0x01292718, 3.0f @ 0x0122DED4; CIntelligentPointer<CThing> vtable 0x01238C6C.
// Shape: the statements, blocks and locals of FableWin.exe 0x02B9B3B0 and its block records in FableWin.pdb; the rate is written in each arm. The body of GetPBestThing is in sight, as in the
// original file (0x00941450 follows this function): then VC7.1 knows that the board pointer does not escape and reads it after the constructor of the pointer (0x009412E1).
// CIsHopscotchBoard is a class of this source file (FableWin.pdb has it in ai_state_group_kid_watch_hopscotch.obj only). Its test of the component is HasTC, as the bytes of 0x00941450 show
// (FableWin.exe 0x02B9C6E0 calls PeekTC<const CTCSingleUserActionPoints> there).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK_PROTECTED
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_STATTYPE
#define FABLE_RETAIL_CTHINGPHYSICSMESHINFO
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHINGOBJECT_HASPROPERTY
#define FABLE_RETAIL_CTHINGOBJECT_HASPROPERTY_MASK_PASS26
#define FABLE_RETAIL_CTHINGOBJECT_STATTYPEFLAGS
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_BESTTHING_BODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_BESTTHING_BODY_NULLTEST
#define FABLE_RETAIL_CTCUSERACTIONPOINTBASE
#define FABLE_RETAIL_STLP_LIST
#include "fable_string.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingObject.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CThingPhysicsMeshInfo.h"
#include "engine/CWorld.h"
#include "engine/CTCUserActionPointBase.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingCompare_Nearest.h"
#include "engine/CAIStateGroup_KidWatchHopscotch.h"

class CIsHopscotchBoard {
public:
    bool operator()(const CThingObject& thing) const
    {
        return thing.HasProperty(0x8000) && thing.HasTC(CTCSingleUserActionPoints::StatGetInterfaceType());
    }
};

bool CAIStateGroup_KidWatchHopscotch::IsRunnable()
{
    if (CWorld::GetFrame() > CreationFrame) {
        if (Fatigued) {
            ActivationFrequency = (float)ActivationCount * FramesPerMin / (float)(CWorld::GetFrame() - CreationFrame);
            if (ActivationFrequency < 2.5f)
                Fatigued = false;
        } else {
            ActivationFrequency = (float)ActivationCount * FramesPerMin / (float)(CWorld::GetFrame() - CreationFrame);
            if (ActivationFrequency > 3.0f)
                Fatigued = true;
        }
    }
    if (!Fatigued) {
        CThingObject* board;
        if (PeekThingSearchTools().GetPBestThing(CIsHopscotchBoard(), CThingCompare_Nearest(GetCreature().PeekPos()), &board)) {
            PHopscotchBoard = board;
            const CTCPhysicsBase* physics;
            PHopscotchBoard->PeekTC(&physics);
            const CThingPhysicsMeshInfo* mesh = physics->GetPhysicsMeshInfo();
            HopscotchCentre = PHopscotchBoard->GetPos() + mesh->ToCentre;
            HopscotchRadius = mesh->BoundingCircleRadius;
            return true;
        }
    }
    return false;
}
