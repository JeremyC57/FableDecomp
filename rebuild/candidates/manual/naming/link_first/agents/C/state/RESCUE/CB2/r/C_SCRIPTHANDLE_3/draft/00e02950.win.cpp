//@ /O2 /Oy /W3 
// NScript::CQ_TraderEscortScript::CInfectedBalverine::Main() -- trader-escort infected balverine: takes scripting control and loops a munch animation until the hero comes within the script-def range (clear its actions) or hits it (a hero special ability other than 14 counts), or the mission fails; then lets the infected trader get up, leaps straight up and removes itself
// Leaf: ?Main@CInfectedBalverine@@
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E02950, 820 bytes (+ int3 padding). Second of the two catalog rows named CInfectedBalverine::Main.
// Callees: CIsThingAlive predicate (vtable 0x012C32F0, CScriptThing copy 0x004ABE90 / dtor 0x004AA840), SetPredicate 0x00F35B10,
//   IsActiveThreadTerminating 0x00F35B30, the scripted-thing handle (CBaseObject ctor 0x0099A380, IsValid 0x00CD23B9,
//   Release 0x00CD2770, PlayCombatAnimation 0x007E73E0, PlayLoopingAnimation 0x007E73F0, ClearAllActionsIncludingLoopingAnimations
//   0x007E7410, IsPerformingScriptTask 0x007E7450, dtor 0x007E74D0), IsDistanceBetweenThingsUnder 0x00CBE2FF (__fastcall),
//   CCharString 0x0099EBF0 / 0x0099EAE0, the script def 0x0143E90C (+0xE0C), the animation-default bool 0x01375748; GameCalls
//   slots 7 NewScriptFrame, 8 StartScriptingEntity, 70 GetHero, 108 RemoveThing; CScriptThing slots 21 MsgIsHitBy (+0x54),
//   41 MsgIsHitBySpecialAbilityFrom (+0xa4), 42 MsgIsHitByAnySpecialAbilityFrom (+0xa8).
//   Strings "ST_MUNCH" 0x012DF540, "SCRIPT_NAME_HERO" 0x0125D1C8, "LEAP_STRAIGHT_UP" 0x012DF518.
// Layout: entity-script model of the landed CDrinkingHobbe::Main 0x00D9BF60 (GameCalls interface copied from it); the handle
//   methods as the landed CBalvMarker::Main 0x00EFEB60 / the PlayLoopingAnimation users. CInfectedBalverine (Ego_r.pdb, 28 bytes):
//   ParentClass +0x14, PMasterData +0x18; CQ_TraderEscortScript retail +0x54 / +0x6D = PDB +0x68 InfectedTraderCanGetUp /
//   +0x81 MissionFailed (the usual quest-script base delta 0x14).
// Shape: generated script code; the distance range is read once into a long local (fild each frame); the hit test's
//   CCharString temporaries are conditional (flag word in ebx).
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_HAUNTED_THING_MEMBERS_PASS31
#define FABLE_RETAIL_SCRIPT_MOVE_ENUM
#define FABLE_RETAIL_CPREDICATEBASE_NOVTABLE
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_GRAVEYARD_SKELETON_MOVIE_CLEANUP_PASS31
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "stlport/fable_map.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CQ_TraderEscortScript.h"
#include "engine/CIsThingAlive.h"
#include "engine/EHeroAbility.h"
#include "engine/fable_script_def_global.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/TRetVoid.h"
#pragma inline_depth(1)
inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingAlive::~CIsThingAlive() { }
#pragma inline_depth()
bool FABLE_FASTCALL IsDistanceBetweenThingsUnder(const CScriptThing& a, const CScriptThing& b, float distance);   // 0x00CBE2FF
namespace NGlobalConsole { extern bool GDefaultToUsingPhysicsInCutsceneAnimations; }   // 0x01375748

void NScript::CQ_TraderEscortScript::CInfectedBalverine::Main()
{
    TRetVoid _Fail_Val;
    SetPredicate(CIsThingAlive(Me));
    Game.NewScriptFrame();
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    CScriptGameResourceObjectScriptedThingBase handle;
    if (handle.IsValid()) handle.Release();
    while (!Game.StartScriptingEntity(Me, handle, (EScriptAIPriority)4)) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    bool done = false;
    long range = pGlobalScriptDef->TE_BalverineTimeToGoDistance;
    while (!done) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        if (!handle.IsPerformingScriptTask()) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            handle.PlayLoopingAnimation("ST_MUNCH", -1, false, false, false, true, NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations, false, false);
        }
        if (IsDistanceBetweenThingsUnder(Me, Game.GetHero(), (float)range)) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            handle.ClearAllActionsIncludingLoopingAnimations();
            done = true;
        }
        if (Me.MsgIsHitBy("SCRIPT_NAME_HERO") || (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") && !Me.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO"))) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            done = true;
        }
        if (ParentClass.MissionFailed) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            break;
        }
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    ParentClass.InfectedTraderCanGetUp = true;
    handle.PlayCombatAnimation("LEAP_STRAIGHT_UP", true, false, false, true, false, false);
    while (handle.IsPerformingScriptTask()) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    Game.RemoveThing(Me, false, true);
}
