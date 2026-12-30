// Leaf: ?Update@CAIStateGroup_WorkAtSchool@@MAEXXZ
// CAIStateGroup_WorkAtSchool::Update() -- teacher loop: walk to the blackboard or a desk at random, mark the lesson on, wait for a pupil seat, then while inside school hours talk to up to four pupils and finally go to a seat and crouch-talk
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009432C0, length 1198 bytes, plain `ret` (virtual).
// Callees: CBaseIntelligentPointer ctor/GetPItem/SetPItem/dtor @ 0x00A01B10/0x00A01B50/0x00A01B90/0x00A01C10 (school pointer
// vtable 0x01244344), LowerBound @ 0x0040F020 (interface 0x23 CTCVillageMember), GetPVillage @ 0x007EE540, GetSchoolTimes @
// 0x00658ACB, PeekWorld @ 0x008FCFA0, GetDummyObject @ 0x004C08C0, GetDummyObjectRecursive @ 0x00942B30 (__fastcall),
// GetPWorldSeed @ 0x008FCFD0, GFROR13 @ 0x00497890, GFRandom @ 0x004CDAE0, GetRandomOccupiedSeatInBuilding @ 0x009431E0,
// AIAction_DoNothing @ 0x0097E200, AIAction_LookAtPos @ 0x0097D580, MoveAndFace @ 0x009425F0, talk helpers @ 0x009428A0 /
// 0x00942C70 / 0x00942820, GetPos @ 0x004C73D0, Terminate @ 0x008FCF40. Data: 2^32 @ 0x0122DCB4, 3.0f @ 0x01292A20.
// Layout: all classes come from the shared headers (WorkBuilding +0x170, PTCGraphicAppearance +0x64, CTCVillage::TeacherTeaching +0xBC,
// CGameTimeManager::Time +0x08).
// Shape: the time-of-day pointer goes through a named local (fixes the eax/ecx rotation of every following lea); the dummy
// names are named CCharStrings, each in its own block; the coin flip is
// `long side = r & 1; bool b = side == 1;` (cmp/sete); MoveAndFace is written in each arm (the common arg-push prefix is
// hoisted by VC7.1) and GFRandom is called inside each talk arm (hoisted too); the look speed is 0.0027777f (0x3B360A13).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_HOMEBUILDING
#define FABLE_RETAIL_CTHINGAICREATURE_SAVE
#define FABLE_RETAIL_CTHINGAICREATURE_WORKBUILDING
#define FABLE_RETAIL_CTHINGAICREATURE_BUILDING_GETTERS_PASS26
#define FABLE_RETAIL_CTHINGBUILDING
#define FABLE_RETAIL_CTHINGOBJECT
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CDEFPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_DUMMYOBJECT
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_CTCVILLAGE_SCHOOLTIMES
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CGAMETIMEMANAGER
#define FABLE_RETAIL_CGAMETIMEMANAGER_GETTIME
#define FABLE_RETAIL_GFRANDOM_OUTOFLINE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEALACTIONS
#define FABLE_RETAIL_WORKATSCHOOL_MOVE
#define FABLE_RETAIL_CAISTATEGROUP_WORKATSCHOOL_STANDANDTALK
#define FABLE_RETAIL_CAISTATEGROUP_WORKATSCHOOL_INITSTATEGROUP
#define FABLE_RETAIL_CAISTATEGROUP_WORKATSCHOOL_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_WORKATSCHOOL_CROUCHANDTALK_DECL
#define FABLE_RETAIL_CAISTATEGROUP_WORKATSCHOOL_STANDANDTEACH_DECL
#define FABLE_RETAIL_CAISTATEGROUP_WORKATSCHOOL_GETRANDOMOCCUPIEDSEAT_DECL
#include "fable_string.h"
#include "engine/EAIAction.h"
#include "engine/EMovementType.h"
#include "engine/C3DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingBuilding.h"
#include "engine/CThingObject.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/CTCVillage.h"
#include "engine/CTCVillageMember.h"
#include "engine/CGameTimeManager.h"
#include "engine/CWorld.h"
#include "engine/GFRandom.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_WorkAtSchool.h"
bool __fastcall GetDummyObjectRecursive(const CThing* thing, const CCharString& name, long index, unsigned long flags, C3DVector& pos, CRightHandedSet& set);   // 0x00942B30

void CAIStateGroup_WorkAtSchool::Update()
{
    CIntelligentPointer<CThingBuilding> school(GetCreature().GetWorkBuilding());
    if (!school.Get()) {
        Terminate();
        return;
    }
    CTCVillageMember* member;
    school->GetTC(CTCVillageMember::StatGetInterfaceType(), &member);
    float startTime;
    float endTime;
    member->GetPVillage()->GetSchoolTimes(startTime, endTime);
    const CGameTimeManager& time_manager = PeekWorld().PeekGameTimeManager();
    float now = time_manager.GetTime();
    C3DVector boardPos;
    CRightHandedSet boardSet;
    {
        CCharString name("ACTION_POINT_BLACKBOARD");
        school->GetTCGraphicAppearance()->GetDummyObject(name, 0, 0, boardPos, boardSet, 1.0f);
    }
    C3DVector deskPos;
    CRightHandedSet deskSet;
    {
        CCharString name("ACTION_POINT_DESK");
        GetDummyObjectRecursive(school.Get(), name, 0, 0, deskPos, deskSet);
    }
    C3DVector boardLook = boardPos + boardSet.GetForward();
    C3DVector deskLook = deskPos + deskSet.GetForward();
    for (;;) {
        unsigned long* seed = GetPWorldSeed();
        *seed = *seed * 0x24A1U + 0x24DFU;
        *seed = GFROR13(*seed);
        long side = *seed & 1;
        bool atBoard = side == 1;
        bool moved;
        if (atBoard)
            moved = MoveAndFace(boardPos, 0.0f, boardLook);
        else
            moved = MoveAndFace(deskPos, 0.0f, deskLook);
        if (!moved)
            break;
        CTCVillageMember* self;
        if (GetCreature().GetTC(CTCVillageMember::StatGetInterfaceType(), &self) && self->GetPVillage())
            self->GetPVillage()->TeacherTeaching = true;
        while (!GetRandomOccupiedSeatInBuilding(*school)) {
            if (AIAction_DoNothing() != AI_ACTION_IN_PROGRESS) {
                Terminate();
                return;
            }
        }
        float time = PeekWorld().PeekGameTimeManager().GetTime();
        if (!school.Get())
            break;
        bool over;
        if (endTime > now)
            over = time > endTime || time < now;
        else
            over = time > endTime && time < now;
        if (over)
            break;
        for (long i = 0; i < 4; ++i) {
            CThing* pupil = GetRandomOccupiedSeatInBuilding(*school);
            if (!pupil)
                break;
            while (AIAction_LookAtPos(ACTION_REPEAT_CALLBACK, pupil->GetPos(), 0x11, 0.0027777f) == AI_ACTION_IN_PROGRESS)
                ;
            bool ok;
            if (atBoard)
                ok = StandAndTeach((float)GFRandom(4, GetPWorldSeed()) + 3.0f);
            else
                ok = StandAndTalk((float)GFRandom(4, GetPWorldSeed()) + 3.0f);
            if (!ok) {
                Terminate();
                return;
            }
        }
        CThing* seat = GetRandomOccupiedSeatInBuilding(*school);
        if (!seat)
            continue;
        if (!MoveAndFace(seat->GetPos(), 1.0f, seat->GetPos()))
            break;
        unsigned long* seed2 = GetPWorldSeed();
        *seed2 = *seed2 * 0x24A1U + 0x24DFU;
        *seed2 = GFROR13(*seed2);
        if (!CrouchAndTalk((float)(*seed2 % 3 + 2)))
            break;
    }
    Terminate();
}