// NScript::CQ_BreakSiegeScript::CImprisonedBanditLeader::Main() -- the captured bandit leader in Break the Siege: live while alive; take scripted control, make him an evil opinion source and pick a random RestlessMarker; until he is freed or the end cut-scene is done: curse at the hero when talked to or hit (the guard answers TEXT_QST_018_GUARD_STOP_THAT), and every 10 s walk to a new random marker; when freed run (horn KNG_HORN if the horn marker is off-screen and far) to MB_OutsideBanditCamp as a monster, or wait out the end cut-scene and go home; then fail the mission (reason 3) or remove himself
// Revisit: inline-depth -- byte-exact through the FABLE_RETAIL_CISTHINGALIVE_CALLED_THING_COPY opt-in (forceinline ctor in a #pragma inline_depth(0) region in CIsThingAlive.h); redo if a pragma-free form turns up (docs/pipeline/INLINE_DEPTH_REVISIT.md)
// Grade: RELOCATION_MATCH (2758 bytes)
// Shape: the CScriptThing copy split -- retail expands the by-value DestMarker copy and its reassignment but calls the copy 0x004ABE90 inside the expanded CIsThingAlive ctor: FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_COPY / _IMPLICIT_ASSIGNMENT + declared-only CCountedPointer<CScriptThing>::operator= 0x00704580 (chunk 836 h2) + overlay FABLE_RETAIL_CISTHINGALIVE_CALLED_THING_COPY (FABLE_FORCEINLINE ctor under #pragma inline_depth(0), as 0x00EE3140) + FABLE_RETAIL_CPREDICATEBASE_NOVTABLE; the inline empty ~CIsThingAlive is FABLE_RETAIL_BANDIT_CAMP_ASSASSIN_INCLASS_MAIN_PASS30, CTimer the ORCHARD_FARMER + BANDIT_FORGER_TIMER_PASS31 opt-ins
// Leaf: ?Main@CImprisonedBanditLeader@CQ_BreakSiegeScript@NScript@@EAEXXZ
// Pick-any: two unreferenced NEQ copies, both bound at HEAD (debt): ??1CIsThingAlive 0x00E241B0 (reached through the emitted vtable; the
//   copies 0x00D2D1A0 / 0x00DA7830 emit, DEBT_BY_CLASS) and ??4CScriptThing 0x008AB980 (IMPLICIT_ASSIGNMENT; landed 0x00DC1770 uses the same opt-in).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D21040, 2758 bytes, thiscall, plain `ret`, frame 0x84.
// Identity (proven): Ego_r.pdb ?Main@CImprisonedBanditLeader@CQ_BreakSiegeScript@NScript@@EAEXXZ; slot 1 of the CImprisonedBanditLeader
//   entity vtable.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CQ_HOBBETOOTHCONTESTSCRIPT_ORCHARD_FARMER
#define FABLE_RETAIL_BANDIT_FORGER_TIMER_PASS31
#define FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_COPY
#define FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_ASSIGNMENT
#define FABLE_RETAIL_CISTHINGALIVE_CALLED_THING_COPY
#define FABLE_RETAIL_CPREDICATEBASE_NOVTABLE
#define FABLE_RETAIL_BANDIT_CAMP_ASSASSIN_INCLASS_MAIN_PASS30
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#include <stdlib.h>
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
template<> CCountedPointer<CScriptThing>& CCountedPointer<CScriptThing>::operator=(const CCountedPointer<CScriptThing>&);   // 0x00704580
#include "engine/C3DVector.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CQ_BreakSiegeScript.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CIsThingAlive.h"
#include "engine/CTimer.h"
#include "engine/TRetVoid.h"
#include "engine/EHeroAbility.h"
#include "engine/EScriptEntityMoveType.h"
#include "engine/fable_script_distance.h"
#include "stlport/fable_containers.h"
// Fidelity: scaffolding, not retail. In Fable.exe's object other scripts used the handle before this function; here this helper does.
namespace {
void UseScriptedThingHandle() { CScriptGameResourceObjectScriptedThingBase handle; }
}
template<> std::vector<CScriptThing>::~vector();              // 0x008AC970
enum EScriptAIPriority { SCRIPT_AI_PRIORITY_LOWEST=0, SCRIPT_AI_PRIORITY_LOW=1, SCRIPT_AI_PRIORITY_MEDIUM=2, SCRIPT_AI_PRIORITY_HIGH=3, SCRIPT_AI_PRIORITY_HIGHEST=4 };
void NScript::CQ_BreakSiegeScript::CImprisonedBanditLeader::Main()
{
    TRetVoid _Fail_Val;
    SetPredicate(CIsThingAlive(Me));
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    CScriptGameResourceObjectScriptedThingBase seh_me;
    if (seh_me.IsValid()) seh_me.Release();
    while (!Game->StartScriptingEntity(Me,seh_me,SCRIPT_AI_PRIORITY_HIGHEST)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    Game->EntitySetAsOpinionSource(Me,"OPINION_SOURCE_INANIMATE_EVIL_HIGH");
    std::vector<CScriptThing> RestlessMarkers;
    Game->GetAllThingsWithScriptName("RestlessMarker",RestlessMarkers);
    CScriptThing DestMarker=RestlessMarkers[rand()%RestlessMarkers.size()];
    CTimer RestlessFrequency;
    RestlessFrequency=5;
    while (!ParentClass.BanditLeaderFree && !ParentClass.EndCutsceneDone) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            Game->EntitySetFacingAngleTowardsThing(Me,Game->GetHero(),false);
            long HLStyleConversationIndex=Game->AddNewConversation(Me,false,false);
            CScriptThing Guard=Game->GetNearestWithScriptName(Me,"GuardHoldingBandit");
            Game->AddPersonToConversation(HLStyleConversationIndex,Guard);
            Game->AddPersonToConversation(HLStyleConversationIndex,Game->GetHero());
            Game->AddLineToConversation(HLStyleConversationIndex,"TEXT_QST_018_PRISONER_CURSES_AT_YOU",false,Me,Game->GetHero());
            Game->AddLineToConversation(HLStyleConversationIndex,"TEXT_QST_018_GUARD_STOP_THAT",false,Guard,Game->GetHero());
            while (!Game->IsConversationActive(HLStyleConversationIndex)) {
                Game->NewScriptFrame();
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            }
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        }
        if (Me.MsgIsHitBy("SCRIPT_NAME_HERO") || (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") && !Me.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL,"SCRIPT_NAME_HERO"))) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            Game->EntitySetFacingAngleTowardsThing(Me,Game->GetHero(),false);
            long HLStyleConversationIndex=Game->AddNewConversation(Me,false,false);
            CScriptThing Guard=Game->GetNearestWithScriptName(Me,"GuardHoldingBandit");
            Game->AddPersonToConversation(HLStyleConversationIndex,Guard);
            Game->AddPersonToConversation(HLStyleConversationIndex,Game->GetHero());
            Game->AddLineToConversation(HLStyleConversationIndex,"TEXT_QST_018_PRISONER_CURSES_AT_YOU_ON_HIT",false,Me,Game->GetHero());
            Game->AddLineToConversation(HLStyleConversationIndex,"TEXT_QST_018_GUARD_STOP_THAT",false,Guard,Game->GetHero());
            while (!Game->IsConversationActive(HLStyleConversationIndex)) {
                Game->NewScriptFrame();
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            }
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        }
        if (!seh_me.IsPerformingScriptTask() && RestlessFrequency.GetTime()==0) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            seh_me.MoveToThing(DestMarker,1.0f,ENTITY_MOVE_WALK,false,true,false,true);
            DestMarker=RestlessMarkers[rand()%RestlessMarkers.size()];
            RestlessFrequency=10;
        }
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    Game->MiniMapRemoveMarker(Me);
    if (!ParentClass.EndCutsceneDone) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        Game->MiniMapAddMarker(Me,"HUD_ORB_QUEST_OPTIONAL");
        if (seh_me.IsValid()) seh_me.Release();
        while (!Game->StartScriptingEntity(Me,seh_me,SCRIPT_AI_PRIORITY_HIGHEST)) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        }
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        Game->EntitySetInFaction(Me,"FACTION_MONSTERS");
        CScriptThing MB_OutsideCamp=Game->GetThingWithScriptName("MB_OutsideBanditCamp");
        if (IsDistanceBetweenThingsOver(Game->GetThingWithScriptName("HornBlowMarker"),Game->GetHero(),10.0f) && !Game->IsCameraPosOnScreen(Game->GetThingWithScriptName("HornBlowMarker").GetPos())) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            Game->PlayCriteriaSoundOnThing(Me,"KNG_HORN");
        }
        while (IsDistanceBetweenThingsOver(Me,MB_OutsideCamp,2.0f)) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            if (!ParentClass.EndCutsceneStarts) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                if (!seh_me.IsPerformingScriptTask()) {
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                    seh_me.MoveToThing(MB_OutsideCamp,0.0f,ENTITY_MOVE_RUN,false,true,false,true);
                }
            } else {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                seh_me.ClearCommands();
                Game->EntitySetInFaction(Me,"FACTION_NEUTRALS");
                while (!ParentClass.EndCutsceneDone) {
                    Game->NewScriptFrame();
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                }
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                Game->EntityTeleportToPosition(Me,Me.GetHomePos(),0.0f,false,false);
                break;
            }
        }
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    }
    if (!ParentClass.EndCutsceneStarts) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        ParentClass.ReasonForFailure=3;
        if (!ParentClass.MissionSucceeded) ParentClass.MissionFailed=true;
    } else {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        Game->MiniMapRemoveMarker(Me);
        Game->RemoveThing(Me,false,true);
    }
}