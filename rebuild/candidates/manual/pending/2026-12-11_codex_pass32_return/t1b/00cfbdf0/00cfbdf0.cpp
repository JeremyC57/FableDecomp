// Leaf: ?Main@CNecropolisGhost@CQ_AwakeningTheOracleScript@NScript@@EAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CISTHINGALIVE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CSCRIPTTHING_ORIGINAL_ACCESS
#define FABLE_RETAIL_CPREDICATEBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#include "engine/TRetVoid.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CQ_AWAKENINGTHEORACLESCRIPT_CNECROPOLISGHOST

#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CQ_AwakeningTheOracleScript.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CTimer.h"
#define FABLE_RETAIL_MINION_GUARD_CHATTER_PASS29
#include "engine/CIsThingAlive.h"
#undef FABLE_RETAIL_MINION_GUARD_CHATTER_PASS29
extern CGameScriptInterfaceBase* pDSTGame;               // 0x0143E8F8
inline CTimer::CTimer() : TimerIndex(pDSTGame->RegisterTimer()) { }
inline CTimer::~CTimer() { pDSTGame->DeregisterTimer(TimerIndex); }
inline CTimer& CTimer::operator=(long time) { pDSTGame->SetTimer(TimerIndex,time); return *this; }
inline long CTimer::GetTime() const { return pDSTGame->GetTimer(TimerIndex); }
inline bool CTimer::operator==(long time) const { return GetTime()==time; }
// Inline-budget: both digging-point assignments call the nested counted-pointer assignment.
#ifdef _MSC_VER
#pragma inline_depth(1)
#endif
FABLE_FORCEINLINE CScriptThing& CScriptThing::operator=(const CScriptThing& other)
{
    PImp = other.PImp;
    return *this;
}
#ifdef _MSC_VER
#pragma inline_depth()
#endif
inline CScriptThing::CScriptThing() { }
inline CScriptThing::~CScriptThing() { }
inline void CScriptThing::SetDataString(const CCharString& text)
{
    CScriptThing* imp = PImp.operator->();
    if (imp)
        imp->SetDataString(text);
}
#include "engine/fable_script_distance.h"
#include "engine/fable_script_text.h"


void NScript::CQ_AwakeningTheOracleScript::CNecropolisGhost::Main()
{
    TRetVoid _Fail_Val;
    SetPredicate(CIsThingAlive(Me));
    Game.NewScriptFrame();
    if (IsActiveThreadTerminating())
        return _Fail_Val.Return();
    CScriptThing DiggingPoint;
    SetGraveNumber();
    if (ParentClass.DiggingPoints.size() > (unsigned long)ParentClass.PositionTaken) {
        if (IsActiveThreadTerminating())
            return _Fail_Val.Return();
        DiggingPoint = ParentClass.DiggingPoints[ParentClass.PositionTaken];
        ++ParentClass.PositionTaken;
    }
    {
        CScriptThing GhostStandsHere = Game.GetNearestWithScriptName(DiggingPoint, "GhostPos");
        GhostStandsHere.SetDataString("SpotTaken");
        Game.EntityTeleportToThing(Me, GhostStandsHere, false);
    }
    if (false) {} else for (;; Game.NewScriptFrame()) {
        if (IsActiveThreadTerminating())
            return _Fail_Val.Return();
        CTimer DiggingFlash;
        CTimer ConvDelay;
        while (Game.IsDiggingSpotEnabled(DiggingPoint)) {
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            if (DiggingFlash == 0) {
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
                Game.CreateEffect("Ghost_Appear_01", Me.GetPos(), "", 0.0f, false, false);
                DiggingFlash = 8;
            }
            if (ConvDelay == 0 && IsDistanceBetweenThingsUnder(Me, Game.GetHero(), 15.0f) && MyGraveNumber < 13) {
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
                Game.CreateEffect("Ghost_Appear_01", Me.GetPos(), "", 0.0f, false, false);
                long HLStyleConversationIndex = Game.AddNewConversation(Me, false, false);
                Game.AddPersonToConversation(HLStyleConversationIndex, Game.GetHero());
                if (Game.EntityGetSex(Me) == 1 /* SEX_MALE */) {
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                    Game.AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_B03_GHOST_MALE_NEAR_GRAVE" + GFIntToCharString(MyGraveNumber), false, Me, Game.GetHero());
                }
                else {
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                    Game.AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_B03_GHOST_NEAR_GRAVE" + GFIntToCharString(MyGraveNumber), false, Me, Game.GetHero());
                }
                ConvDelay = 16;
            }
        }
        if (IsActiveThreadTerminating())
            return _Fail_Val.Return();
        Game.CreateEffect("Ghost_Appear_01", Me.GetPos(), "", 0.0f, false, false);
        if (ParentClass.DiggingPoints.size() != 0) {
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            if (false) {} else for (long i = 0; i < ParentClass.DiggingPoints.size(); ++i) {
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
                DiggingPoint = ParentClass.DiggingPoints[i];
                if (Game.GetNearestWithScriptName(DiggingPoint, "GhostPos").GetDataString() != "SpotTaken") {
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                    break;
                }
                else {
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                }
            }
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            CScriptThing GhostStandsHere = Game.GetNearestWithScriptName(DiggingPoint, "GhostPos");
            if (GhostStandsHere.GetDataString() != "SpotTaken") {
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
                Game.EntityTeleportToThing(Me, GhostStandsHere, false);
                GhostStandsHere.SetDataString("SpotTaken");
                SetGraveNumber();
                Game.EntitySetFacingAngleTowardsThing(Me, DiggingPoint, false);
            }
            else {
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
                Game.RemoveThing(Me, false, true);
            }
        }
        else {
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            Game.RemoveThing(Me, false, true);
        }
    }
}
