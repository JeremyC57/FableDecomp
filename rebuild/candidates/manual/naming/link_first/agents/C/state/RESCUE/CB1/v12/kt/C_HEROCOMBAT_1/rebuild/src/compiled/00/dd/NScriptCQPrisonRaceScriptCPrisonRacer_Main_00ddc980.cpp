// Leaf: ?Main@CPrisonRacer@CQ_PrisonRaceScript@NScript@@EAEXXZ
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR
#define FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#define FABLE_RETAIL_SCRIPT_MOVE_ENUM
#define FABLE_RETAIL_PRISONRACER_MAIN
#define FABLE_RETAIL_CQ_PRISONRACESCRIPT_MAIN
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CGameScriptInterface.h"
#include "engine/CQ_PrisonRaceScript.h"
#include "engine/EScriptEntityMoveType.h"
inline bool CScriptThing::IsAlive() const { return !PImp.IsNull() && PImp->IsAlive(); }
using std::vector;
long FABLE_FASTCALL GFCharStringToInt(const CCharString&);
extern CGameScriptInterfaceBase* pDSTGame;
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/fable_script_def_global.h"          // pGlobalScriptDef 0x0143E90C (CDefPointer<const CScriptDef>; agentNF60: was a local CScriptDef model and `CScriptDef* pGlobalScriptDef`)
float __fastcall GetDistanceBetweenThings(const CScriptThing& a, const CScriptThing& b);   // 0x00CBE512
bool __fastcall IsDistanceBetweenThingsUnder(const CScriptThing& a, const CScriptThing& b, float distance);   // 0x00CBE2FF
// CTimer: the retail model from engine/CTimer.h (Ego_r.pdb CTimer {long TimerIndex}, 0x4; the setter is the retail
//   operator=(long), Ego_r 0x00CCE720). Bodies the row expands inline follow the include.
#include "engine/CTimer.h"
inline CTimer::CTimer() { TimerIndex = pDSTGame->RegisterTimer(); }
inline CTimer::~CTimer() { pDSTGame->DeregisterTimer(TimerIndex); }
FABLE_FORCEINLINE CTimer& CTimer::operator=(long time) { pDSTGame->SetTimer(TimerIndex, time); return *this; }
FABLE_FORCEINLINE long CTimer::GetTime() const { return pDSTGame->GetTimer(TimerIndex); }
void NScript::CQ_PrisonRaceScript::CPrisonRacer::Main()
{
    while (!ParentClass.RaceStarted) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    CScriptGameResourceObjectScriptedThingBase racer;
    if (racer.IsValid())
        racer.Release();
    while (!Game->StartScriptingEntity(Me, racer, SCRIPT_AI_PRIORITY_HIGHEST)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    Game->EntitySetMaxRunningSpeed(Me, pGlobalScriptDef->PrisonRacerRunSpeed - ParentClass.RacerSpeed * 0.02f);
    ParentClass.RacerSpeed++;
    CScriptThing warden = Game->GetThingWithScriptName("PrisonRaceWarden");
    bool sprinting = false;
    CTimer sprintTimer;
    CTimer restTimer;
    restTimer = 5;
    CScriptThing marker = Game->GetNearestWithScriptName(Me, "RaceMarker");
    vector<CScriptThing> speedChecks;
    Game->GetAllThingsWithScriptName("WaypointSpeedCheck", speedChecks);
    for (;;) {
        if (IsActiveThreadTerminating())
            return;
        if (Game->GetWorldFrame() % 4 == 0) {
            if (IsActiveThreadTerminating())
                return;
            float nearest = 1000.0f;
            for (unsigned long i = 0; i < speedChecks.size(); ++i) {
                float distance = GetDistanceBetweenThings(Me, speedChecks[i]);
                if (distance < nearest) {
                    nearest = distance;
                    RaceWaypointIndex = GFCharStringToInt(speedChecks[i].GetDataString());
                }
            }
        }
        if (!sprinting && ParentClass.NearestRaceMarker > RaceWaypointIndex) {
            if (IsActiveThreadTerminating())
                {
#pragma inline_depth(0)
                    return;
#pragma inline_depth()
                }
            sprinting = true;
            sprintTimer = pGlobalScriptDef->PrisonRacerSprintMaxTimeSeconds;
            Game->EntitySetMaxRunningSpeed(Me, pGlobalScriptDef->PrisonRacerSprintSpeed - ParentClass.RacerSpeed * 0.02f);
            ParentClass.MakeRacerComment(Me, "SPRINT");
        }
        if (sprinting && sprintTimer.GetTime() == 0) {
            if (IsActiveThreadTerminating())
                {
#pragma inline_depth(0)
                    return;
#pragma inline_depth()
                }
            sprinting = false;
            restTimer = pGlobalScriptDef->PrisonRacerSprintRestTimeSeconds;
            Game->EntitySetMaxRunningSpeed(Me, pGlobalScriptDef->PrisonRacerRunSpeed - ParentClass.RacerSpeed * 0.02f);
            ParentClass.MakeRacerComment(Me, "SLOW");
        }
        if (marker.IsAlive()) {
            if (IsActiveThreadTerminating())
                return;
            if (!racer.IsPerformingScriptTask()) {
                if (IsActiveThreadTerminating())
                    {
#pragma inline_depth(0)
                        return;
#pragma inline_depth()
                    }
                marker = Game->GetNearestWithScriptName(Me, "RaceMarker");
                CScriptThing speedCheck = Game->GetNearestWithScriptName(Me, "WaypointSpeedCheck");
                RaceWaypointIndex = GFCharStringToInt(speedCheck.GetDataString());
                racer.FollowPreCalculatedRoute(marker, ENTITY_MOVE_RUN, false, true);
            }
        }
        if (ParentClass.HeroWonRace) {
            if (IsActiveThreadTerminating())
                {
#pragma inline_depth(0)
                    return;
#pragma inline_depth()
                }
            racer.ClearCommands();
            do {
                Game->NewScriptFrame();
            } while (!IsActiveThreadTerminating());
            {
#pragma inline_depth(0)
                return;
#pragma inline_depth()
            }
        }
        if (IsDistanceBetweenThingsUnder(warden, Me, 5.0f)) {
            if (IsActiveThreadTerminating())
                {
#pragma inline_depth(0)
                    return;
#pragma inline_depth()
                }
            ParentClass.RaceEnded = true;
        }
        Game->NewScriptFrame();
    }
}
