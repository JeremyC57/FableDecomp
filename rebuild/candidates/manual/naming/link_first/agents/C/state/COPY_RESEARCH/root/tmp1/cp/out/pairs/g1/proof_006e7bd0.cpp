// NScript::CPersonalScript_GlobalThingsScript::CTargetForKey::Main() -- the Minion Camp silver-key target: set an alive predicate over Me; once the target is done or the Minion Camp quest is active, remove Me (the later code still runs); otherwise wait until Me is hit, then make the silver key at "GenerateKeyHere", play CS_STANDING_STONE with the hero inside a paused movie sequence, make the end-game focal site persistent and give it the "nothing stuck" click text, mark the target done and remove Me
// Inline-budget: /Og- with `#pragma optimize("g",on)` and /d2vol8 select VC7.1's budget inliner (docs/pipeline/GOTCHAS.md, 0x00D17A80), which leaves the movie handle's counted release 0x006E7AB0 called in the expanded ~CScriptGameResourceObjectMovieBase, as in the landed 0x00D0FE80; its unused movie copies are retail's
// Leaf: ?Main@CTargetForKey@CPersonalScript_GlobalThingsScript@NScript@@EAEXXZ
// Flags: /O2 /Oy /W3 /Og- /d2vol8
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CE15E0, 954 bytes, plain `ret`; entity-script vtable 0x012C3418 slot 1.
// Callees: CIsThingAlive (vtable 0x012C32F0) over CScriptThing copy 0x004ABE90 / ~CScriptThing 0x004AA840, SetPredicate 0x00F35B10,
//   IsActiveThreadTerminating 0x00F35B30, CCharString 0x0099EBF0 / ~ 0x0099EAE0, CBaseObject 0x0099A380 / operator= 0x0099A3B0 / ~ 0x0099A430,
//   CCountedPointer<ScriptedThingBase>::operator= 0x008AB1E0, ~ScriptedThingBase 0x007E74D0, the cast map 0x00CDBF70 / 0x00CDBFB0 / 0x00CD3D2E,
//   the movie handle's counted release 0x006E7AB0, RunCutsceneMacro 0x00CBFB7D; CScriptThing slots 21 MsgIsHitBy and 4 SetDataString (expanded, as
//   the home 0x004AA930 has it); CGameScriptInterfaceBase slots 7, 8, 70, 72, 77, 99, 108, 284, 370, 376, 379, 477.
// Layout: Ego_r.pdb CTargetForKey, 0x20 bytes: ParentClass +0x14, PMasterData +0x18, TargetForKeyDone +0x1c.
// Locals: FableWin.pdb (PutKeyHere, seh_hero, mymap, speech_movie, PauseMyEntitiesPlease, Stone, _Fail_Val); the one-member SpeechMovie scope is
//   inferred from the cleanup order, as in 0x00D0FE80 (the PDB has the plain local speech_movie).
#define FABLE_TEST_ALLOCS
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR
#define FABLE_RETAIL_C3DVECTOR
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_SPEECH_SCOPE
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_CTOR_NOINLINE
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_SCOPED_MOVIE_PASS33
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_FORCEINLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_FORCEINLINE_ASSIGN
#define FABLE_RETAIL_CCOUNTEDPOINTER_ASSIGN_DECL_ONLY
#define FABLE_RETAIL_EMPTY_SCRIPT_ALIVE_CTOR_PASS31
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_map.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CPersonalScript_GlobalThingsScript.h"
#include "engine/CIsThingAlive.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/fable_script_cutscene.h"
#include "engine/TRetVoid.h"
#include "engine/C3DVector.h"
bool __fastcall IsDistanceFromThingToPositionOver(const CScriptThing&, const C3DVector&, float);
#include "engine/fable_script_distance.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CEntityScriptBinding.h"
// Expanded at this row's one site, text of the home 0x004AA930.
inline NScript::CIsThingAlive::~CIsThingAlive() { }
inline void CScriptThing::SetDataString(const CCharString& data) { if (!PImp.IsNull()) PImp->SetDataString(data); }

inline void NScript::CPersonalScript_GlobalThingsScript::CClickableDoor::Main()
{
Game.CloseDoor(Me);
while (!IsActiveThreadTerminating()) {
 if (Me.MsgIsUsedBy("SCRIPT_NAME_HERO")) { if (IsActiveThreadTerminating()) return;
  IsDoorOpen = !IsDoorOpen;
  if (IsDoorOpen) { if (IsActiveThreadTerminating()) return; Game.OpenDoor(Me); } else { if (IsActiveThreadTerminating()) return; Game.CloseDoor(Me); }
 }
 Game.NewScriptFrame();
}
}

inline void NScript::CPersonalScript_GlobalThingsScript::CTeleportPoint::Main()
{

}

inline void NScript::CPersonalScript_GlobalThingsScript::CHERO_GUILD_TELEPORT_MARKER::Main()
{
if (Game.IsTeleporterActive(Me)) return; if (IsActiveThreadTerminating()) return;
while (!(Game.IsRegionLoaded("LookoutPoint") && Game.IsObjectInThingsPossession("OBJECT_GUILD_SEAL_1", Game.GetHero()))) { Game.NewScriptFrame(); if (IsActiveThreadTerminating()) return; }
if (IsActiveThreadTerminating()) return; Game.SetTeleporterAsActive(Me, true);
}

inline void NScript::CPersonalScript_GlobalThingsScript::COF_MainGates::Main()
{
SetPredicate(CIsThingAlive(Me));
Game.NewScriptFrame();
if (IsActiveThreadTerminating()) return;
if (!Game.IsQuestActive("Q_OrchardFarmRaid")) { if (IsActiveThreadTerminating()) return; Game.OpenDoor(Me); }
}

inline void NScript::CPersonalScript_GlobalThingsScript::CKG_Gate::Main()
{
SetPredicate(CIsThingAlive(Me));
Game.NewScriptFrame();
if (IsActiveThreadTerminating()) return;
if (Game.IsQuestCompleted("Q_HeroSoulsThunder") || Game.IsQuestCompleted("Q_HeroSoulsArena")) { if (IsActiveThreadTerminating()) return; Game.OpenDoor(Me); }
}

inline void NScript::CPersonalScript_GlobalThingsScript::CDragonGate::Main()
{
SetPredicate(CIsThingAlive(Me));
Game.NewScriptFrame();
if (IsActiveThreadTerminating()) return;
Game.SetThingAsUsable(Me, false);
}

inline void NScript::CPersonalScript_GlobalThingsScript::CInvisibleBarrier::Main()
{
do { Game.NewScriptFrame(); } while (!IsActiveThreadTerminating());
}

inline void NScript::CPersonalScript_GlobalThingsScript::CBSGateGuard::Main()
{
SetPredicate(CIsThingAlive(Me));
Game.NewScriptFrame();
if (IsActiveThreadTerminating()) return;
CScriptGameResourceObjectScriptedThingBase scripted;
if (scripted.IsValid()) scripted.Release();
while (!Game.StartScriptingEntity(Me, scripted, (EScriptAIPriority)1)) { Game.NewScriptFrame(); if (IsActiveThreadTerminating()) return; }
if (IsActiveThreadTerminating()) return;
if (IsDistanceFromThingToPositionOver(Me, Me.GetHomePos(), 1.0f)) { if (IsActiveThreadTerminating()) return;
 C3DVector home = Me.GetHomePos();
 while (IsDistanceFromThingToPositionOver(scripted.GetScriptThing(), home, 2.0f)) {
  Game.NewScriptFrame(); if (IsActiveThreadTerminating()) return;
  scripted.MoveToPosition(home, 0.0f, (EScriptEntityMoveType)0, false, true);
  while (scripted.IsPerformingScriptTask()) { Game.NewScriptFrame(); if (IsActiveThreadTerminating()) return; }
  if (IsActiveThreadTerminating()) return;
 }
 if (IsActiveThreadTerminating()) return;
 Game.EntitySetFacingAngleTowardsThing(Me, Game.GetHero(), true);
}
do { Game.NewScriptFrame(); } while (!IsActiveThreadTerminating());
}

inline void NScript::CPersonalScript_GlobalThingsScript::CTargetForKey::Main()
{
    TRetVoid _Fail_Val;
    SetPredicate(CIsThingAlive(Me));
    Game.NewScriptFrame();
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    if (TargetForKeyDone || Game.IsQuestActive("Q_MinionCamp")) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        Game.RemoveThing(Me, false, true);
    }
    while (!Me.MsgIsHitBy("")) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    CScriptThing PutKeyHere = Game.GetNearestWithScriptName(Me, "GenerateKeyHere");
    {
        CScriptGameResourceObjectScriptedThingBase seh_hero;
        Game.StartScriptingEntity(Game.GetHero(), seh_hero, (EScriptAIPriority)4);
        Game.CreateObjectOnEntity("OBJECT_SILVER_KEY", PutKeyHere, "");
        std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> mymap;
        mymap["HERO"] = seh_hero;
        SpeechMovie speech;
        Game.StartMovieSequence("", speech.movie);
        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
        Game.Pause(1.0f);
        RunCutsceneMacro("CS_STANDING_STONE", mymap, 0, 0, false, true);
    }
    CScriptThing Stone = Game.GetThingWithScriptName("EndGameFocalSite");
    Game.SetThingPersistent(Stone, true);
    Stone.SetDataString("TXT_CLICK_NOTHING_STUCK");
    TargetForKeyDone = true;
    Game.RemoveThing(Me, false, true);
}

inline void NScript::CPersonalScript_GlobalThingsScript::CEndGameBarrier::Main()
{
SetPredicate(CIsThingAlive(Me));
Game.NewScriptFrame();
if (IsActiveThreadTerminating()) return;
ForceField1 = Game.CreateEffect("NEW_RED_FORCEFIELD_IDLE_01", Me.GetPos(), "", Me.GetAngleXY(), false, false);
ForceField2 = Game.CreateEffect("NEW_RED_FORCEFIELD_IDLE_02", Me.GetPos(), "", Me.GetAngleXY(), false, false);
while (!IsActiveThreadTerminating()) {
 if (ForceField1.IsDead() && ForceField2.IsDead()) { if (IsActiveThreadTerminating()) return;
  ForceField1 = Game.CreateEffect("NEW_RED_FORCEFIELD_IDLE_01", Me.GetPos(), "", Me.GetAngleXY(), false, false);
  ForceField2 = Game.CreateEffect("NEW_RED_FORCEFIELD_IDLE_02", Me.GetPos(), "", Me.GetAngleXY(), false, false);
 }
 Game.NewScriptFrame();
}
}

inline void NScript::CPersonalScript_GlobalThingsScript::CLadyGreysBed::Main()
{
while (!Me.MsgIsUsedBy("SCRIPT_NAME_HERO")) { Game.NewScriptFrame(); if (IsActiveThreadTerminating()) return; } if (IsActiveThreadTerminating()) return;
bool slept;
while (!Game.MsgOnHeroSlept(slept)) { Game.NewScriptFrame(); if (IsActiveThreadTerminating()) return; }
if (IsActiveThreadTerminating()) return; Game.GiveHeroObject("OBJECT_SILVER_KEY", -1, false);
}

inline void NScript::CPersonalScript_GlobalThingsScript::CMK_HS2_SOUL::Main()
{
while (PMasterData->CurrentHeroSoulsPosition <= 0) { Game.NewScriptFrame(); if (IsActiveThreadTerminating()) return; } if (IsActiveThreadTerminating()) return;
CScriptThing effect = Game.CreateEffect("DG_SOUL_TRAPPED", Me.GetPos(), "", Me.GetAngleXY(), false, false);
while (!IsActiveThreadTerminating()) {
 if (!effect.IsAlive()) { if (IsActiveThreadTerminating()) return; effect = Game.CreateEffect("DG_SOUL_TRAPPED", Me.GetPos(), "", Me.GetAngleXY(), false, false); }
 Game.NewScriptFrame();
}
}

inline void NScript::CPersonalScript_GlobalThingsScript::CMK_HS3_SOUL::Main()
{
while (PMasterData->CurrentHeroSoulsPosition <= 1) { Game.NewScriptFrame(); if (IsActiveThreadTerminating()) return; } if (IsActiveThreadTerminating()) return;
CScriptThing effect = Game.CreateEffect("DG_SOUL_TRAPPED", Me.GetPos(), "", Me.GetAngleXY(), false, false);
while (!IsActiveThreadTerminating()) {
 if (!effect.IsAlive()) { if (IsActiveThreadTerminating()) return; effect = Game.CreateEffect("DG_SOUL_TRAPPED", Me.GetPos(), "", Me.GetAngleXY(), false, false); }
 Game.NewScriptFrame();
}
}

inline void NScript::CPersonalScript_GlobalThingsScript::CMK_HSE_SOUL::Main()
{
while (PMasterData->CurrentHeroSoulsPosition <= 2) { Game.NewScriptFrame(); if (IsActiveThreadTerminating()) return; } if (IsActiveThreadTerminating()) return;
CScriptThing effect = Game.CreateEffect("DG_SOUL_TRAPPED", Me.GetPos(), "", Me.GetAngleXY(), false, false);
while (!IsActiveThreadTerminating()) {
 if (!effect.IsAlive()) { if (IsActiveThreadTerminating()) return; effect = Game.CreateEffect("DG_SOUL_TRAPPED", Me.GetPos(), "", Me.GetAngleXY(), false, false); }
 Game.NewScriptFrame();
}
}

void NScript::CPersonalScript_GlobalThingsScript::Main()
{
    AddEntityScriptBinding(new CEntityScriptBinding<CPersonalScript_GlobalThingsScript>("ClickableDoor", this, &CClickableDoor::Alloc, 0));
    AddEntityScriptBinding(new CEntityScriptBinding<CPersonalScript_GlobalThingsScript>("TeleportPoint", this, &CTeleportPoint::Alloc, 0));
    AddEntityScriptBinding(new CEntityScriptBinding<CPersonalScript_GlobalThingsScript>("HERO_GUILD_TELEPORT_MARKER", this, &CHERO_GUILD_TELEPORT_MARKER::Alloc, 0));
    AddEntityScriptBinding(new CEntityScriptBinding<CPersonalScript_GlobalThingsScript>("OF_MainGates", this, &COF_MainGates::Alloc, 0));
    AddEntityScriptBinding(new CEntityScriptBinding<CPersonalScript_GlobalThingsScript>("KG_Gate", this, &CKG_Gate::Alloc, 0));
    AddEntityScriptBinding(new CEntityScriptBinding<CPersonalScript_GlobalThingsScript>("DragonGate", this, &CDragonGate::Alloc, 0));
    AddEntityScriptBinding(new CEntityScriptBinding<CPersonalScript_GlobalThingsScript>("InvisibleBarrier", this, &CInvisibleBarrier::Alloc, 0));
    AddEntityScriptBinding(new CEntityScriptBinding<CPersonalScript_GlobalThingsScript>("BSGateGuard", this, &CBSGateGuard::Alloc, 0));
    AddEntityScriptBinding(new CEntityScriptBinding<CPersonalScript_GlobalThingsScript>("TargetForKey", this, &CTargetForKey::Alloc, 0));
    AddEntityScriptBinding(new CEntityScriptBinding<CPersonalScript_GlobalThingsScript>("EndGameBarrier", this, &CEndGameBarrier::Alloc, 0));
    AddEntityScriptBinding(new CEntityScriptBinding<CPersonalScript_GlobalThingsScript>("LadyGreysBed", this, &CLadyGreysBed::Alloc, 0));
    AddEntityScriptBinding(new CEntityScriptBinding<CPersonalScript_GlobalThingsScript>("MK_HS2_SOUL", this, &CMK_HS2_SOUL::Alloc, 0));
    AddEntityScriptBinding(new CEntityScriptBinding<CPersonalScript_GlobalThingsScript>("MK_HS3_SOUL", this, &CMK_HS3_SOUL::Alloc, 0));
    AddEntityScriptBinding(new CEntityScriptBinding<CPersonalScript_GlobalThingsScript>("MK_HSE_SOUL", this, &CMK_HSE_SOUL::Alloc, 0));
    PostAddScriptedEntities();
    Game->PostAddScriptedEntities();
}

#include "engine/CQ_ArenaHoldingScriptScript.h"
#include "engine/ETextGroupSelectionMethod.h"
#include "engine/EScriptAIPriority.h"
#include "engine/EHeroAbility.h"
void FABLE_FASTCALL FadeOutAndKillEntity(const CScriptThing&,float,bool,bool);

inline void NScript::CQ_ArenaHoldingScriptScript::COakvaleFan::Main()
{
    CScriptGameResourceObjectScriptedThingBase seh_me;
    if (seh_me.IsValid()) seh_me.Release();
    while (!Game.StartScriptingEntity(Me, seh_me, (EScriptAIPriority)4)) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) return;
    }
    if (IsActiveThreadTerminating()) return;
    bool Introduced = false;
    bool GivenHelmet = false;
    while (!ParentClass.PlayerAttackedFans && !ParentClass.ArenaOver) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) return;
        if (Me.MsgIsHitBy("SCRIPT_NAME_HERO") || (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") && !Me.MsgIsHitBySpecialAbilityFrom((EHeroAbility)14, "SCRIPT_NAME_HERO"))) {
            if (IsActiveThreadTerminating()) return;
            ParentClass.PlayerAttackedFans = true;
        }
        if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
            if (IsActiveThreadTerminating()) return;
            if (Game.IsQuestCompleted("Q_Arena")) {
                if (IsActiveThreadTerminating()) return;
                if (GivenHelmet) {
                    if (IsActiveThreadTerminating()) return;
                    CScriptGameResourceObjectMovieBase speech_movie;
                    Game.StartMovieSequence("", speech_movie);
                    CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                    if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                        seh_me.Speak(Game.GetHero(), "TEXT_QST_005_V2_FAN_OAKVALE_WELL_DONE_REPEAT", (ETextGroupSelectionMethod)0, false, true, false);
                        while (seh_me.IsPerformingScriptTask()) {
                            Game.NewScriptFrame();
                            if (IsActiveThreadTerminating()) return;
                        }
                        if (IsActiveThreadTerminating()) return;
                    }
                } else {
                    if (IsActiveThreadTerminating()) return;
                    {
                        CScriptGameResourceObjectMovieBase speech_movie;
                        Game.StartMovieSequence("", speech_movie);
                        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                        if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                            seh_me.Speak(Game.GetHero(), "TEXT_QST_005_V2_FAN_OAKVALE_WELL_DONE", (ETextGroupSelectionMethod)0, false, true, false);
                            while (seh_me.IsPerformingScriptTask()) {
                                Game.NewScriptFrame();
                                if (IsActiveThreadTerminating()) return;
                            }
                            if (IsActiveThreadTerminating()) return;
                        }
                    }
                    Game.GiveHeroObject("OBJECT_HERO_HELMET_CHAINMAIL", -1, false);
                    Game.RemoveItemFromContainer(Me, "OBJECT_HERO_HELMET_CHAINMAIL");
                    GivenHelmet = true;
                }
            } else {
                if (IsActiveThreadTerminating()) return;
                if (Introduced) {
                    if (IsActiveThreadTerminating()) return;
                    CScriptGameResourceObjectMovieBase speech_movie;
                    Game.StartMovieSequence("", speech_movie);
                    CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                    if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                        seh_me.Speak(Game.GetHero(), "TEXT_QST_005_V2_FAN_OAKVALE_INTRO_SECOND", (ETextGroupSelectionMethod)0, false, true, false);
                        while (seh_me.IsPerformingScriptTask()) {
                            Game.NewScriptFrame();
                            if (IsActiveThreadTerminating()) return;
                        }
                        if (IsActiveThreadTerminating()) return;
                    }
                } else {
                    if (IsActiveThreadTerminating()) return;
                    CScriptGameResourceObjectMovieBase speech_movie;
                    Game.StartMovieSequence("", speech_movie);
                    CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                    if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                        seh_me.Speak(Game.GetHero(), "TEXT_QST_005_V2_FAN_OAKVALE_INTRO_FIRST", (ETextGroupSelectionMethod)0, false, true, false);
                        while (seh_me.IsPerformingScriptTask()) {
                            Game.NewScriptFrame();
                            if (IsActiveThreadTerminating()) return;
                        }
                        if (IsActiveThreadTerminating()) return;
                    }
                    Introduced = true;
                }
            }
        }
    }
    if (IsActiveThreadTerminating()) return;
    if (ParentClass.PlayerAttackedFans) {
        if (IsActiveThreadTerminating()) return;
        if (seh_me.IsValid()) seh_me.Release();
        while (!ParentClass.FansCanLeaveNow) {
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating()) return;
        }
        if (IsActiveThreadTerminating()) return;
        if (seh_me.IsValid()) seh_me.Release();
        while (!Game.StartScriptingEntity(Me, seh_me, (EScriptAIPriority)4)) {
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating()) return;
        }
        if (IsActiveThreadTerminating()) return;
        seh_me.MoveToPosition(Game.GetThingWithScriptName("FanLeavingMarker").GetPos(), 1.0f, (EScriptEntityMoveType)1, false, true);
        while (seh_me.IsPerformingScriptTask()) {
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating()) return;
        }
        if (IsActiveThreadTerminating()) return;
        FadeOutAndKillEntity(Me, 1.0f, true, true);
    } else {
        if (IsActiveThreadTerminating()) return;
        seh_me.MoveToPosition(Game.GetThingWithScriptName("FanLeavingMarker").GetPos(), 1.0f, (EScriptEntityMoveType)0, false, true);
        while (seh_me.IsPerformingScriptTask()) {
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating()) return;
            if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
                if (IsActiveThreadTerminating()) return;
                seh_me.ClearCommands();
                if (GivenHelmet) {
                    if (IsActiveThreadTerminating()) return;
                    CScriptGameResourceObjectMovieBase speech_movie;
                    Game.StartMovieSequence("", speech_movie);
                    CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                    if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                        seh_me.Speak(Game.GetHero(), "TEXT_QST_005_V2_FAN_OAKVALE_WELL_DONE_REPEAT", (ETextGroupSelectionMethod)0, false, true, false);
                        while (seh_me.IsPerformingScriptTask()) {
                            Game.NewScriptFrame();
                            if (IsActiveThreadTerminating()) return;
                        }
                        if (IsActiveThreadTerminating()) return;
                    }
                } else {
                    if (IsActiveThreadTerminating()) return;
                    {
                        CScriptGameResourceObjectMovieBase speech_movie;
                        Game.StartMovieSequence("", speech_movie);
                        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                        if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                            seh_me.Speak(Game.GetHero(), "TEXT_QST_005_V2_FAN_OAKVALE_WELL_DONE", (ETextGroupSelectionMethod)0, false, true, false);
                            while (seh_me.IsPerformingScriptTask()) {
                                Game.NewScriptFrame();
                                if (IsActiveThreadTerminating()) return;
                            }
                            if (IsActiveThreadTerminating()) return;
                        }
                    }
                    Game.GiveHeroObject("OBJECT_HERO_HELMET_CHAINMAIL", -1, false);
                    Game.RemoveItemFromContainer(Me, "OBJECT_HERO_HELMET_CHAINMAIL");
                    GivenHelmet = true;
                }
                seh_me.MoveToPosition(Game.GetThingWithScriptName("FanLeavingMarker").GetPos(), 1.0f, (EScriptEntityMoveType)0, false, true);
            }
            if (Me.MsgIsHitBy("SCRIPT_NAME_HERO") || (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") && !Me.MsgIsHitBySpecialAbilityFrom((EHeroAbility)14, "SCRIPT_NAME_HERO"))) {
                if (IsActiveThreadTerminating()) return;
                seh_me.ClearCommands();
                if (!ParentClass.InHitCutsceneAlready) {
                    if (IsActiveThreadTerminating()) return;
                    ParentClass.InHitCutsceneAlready = true;
                    CScriptGameResourceObjectMovieBase speech_movie;
                    Game.StartMovieSequence("", speech_movie);
                    CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                    if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                        seh_me.Speak(Game.GetHero(), "TEXT_QST_005_V2_FAN_OAKVALE_LEAVING_HIT", (ETextGroupSelectionMethod)0, false, true, false);
                        while (seh_me.IsPerformingScriptTask()) {
                            Game.NewScriptFrame();
                            if (IsActiveThreadTerminating()) return;
                        }
                        if (IsActiveThreadTerminating()) return;
                    }
                    ParentClass.InHitCutsceneAlready = false;
                }
                seh_me.MoveToPosition(Game.GetThingWithScriptName("FanLeavingMarker").GetPos(), 1.0f, (EScriptEntityMoveType)1, false, true);
            }
        }
        if (IsActiveThreadTerminating()) return;
        FadeOutAndKillEntity(Me, 1.0f, true, true);
    }
}
inline void NScript::CQ_ArenaHoldingScriptScript::CBowerstoneFan::Main()
{
    CScriptGameResourceObjectScriptedThingBase seh_me;
    if (seh_me.IsValid()) seh_me.Release();
    while (!Game.StartScriptingEntity(Me, seh_me, (EScriptAIPriority)4)) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) return;
    }
    if (IsActiveThreadTerminating()) return;
    bool Spoken = false;
    while (!ParentClass.PlayerAttackedFans && !ParentClass.ArenaOver) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) return;
        if (Me.MsgIsHitBy("SCRIPT_NAME_HERO") || (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") && !Me.MsgIsHitBySpecialAbilityFrom((EHeroAbility)14, "SCRIPT_NAME_HERO"))) {
            if (IsActiveThreadTerminating()) return;
            ParentClass.PlayerAttackedFans = true;
        }
        if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
            if (IsActiveThreadTerminating()) return;
            if (Game.IsQuestCompleted("Q_Arena")) {
                if (IsActiveThreadTerminating()) return;
                if (Spoken) {
                    if (IsActiveThreadTerminating()) return;
                    CScriptGameResourceObjectMovieBase speech_movie;
                    Game.StartMovieSequence("", speech_movie);
                    CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                    if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                        seh_me.Speak(Game.GetHero(), "TEXT_QST_005_V2_FAN_BOWERSTONE_WELL_DONE_REPEAT", (ETextGroupSelectionMethod)0, false, true, false);
                        while (seh_me.IsPerformingScriptTask()) {
                            Game.NewScriptFrame();
                            if (IsActiveThreadTerminating()) return;
                        }
                        if (IsActiveThreadTerminating()) return;
                    }
                } else {
                    if (IsActiveThreadTerminating()) return;
                    {
                        CScriptGameResourceObjectMovieBase speech_movie;
                        Game.StartMovieSequence("", speech_movie);
                        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                        if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                            seh_me.Speak(Game.GetHero(), "TEXT_QST_005_V2_FAN_BOWERSTONE_WELL_DONE", (ETextGroupSelectionMethod)0, false, true, false);
                            while (seh_me.IsPerformingScriptTask()) {
                                Game.NewScriptFrame();
                                if (IsActiveThreadTerminating()) return;
                            }
                            if (IsActiveThreadTerminating()) return;
                        }
                        Spoken = true;
                    }
                }
            } else {
                if (IsActiveThreadTerminating()) return;
                if (Spoken) {
                    if (IsActiveThreadTerminating()) return;
                    CScriptGameResourceObjectMovieBase speech_movie;
                    Game.StartMovieSequence("", speech_movie);
                    CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                    if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                        seh_me.Speak(Game.GetHero(), "TEXT_QST_005_V2_FAN_BOWERSTONE_INTRO_SECOND", (ETextGroupSelectionMethod)0, false, true, false);
                        while (seh_me.IsPerformingScriptTask()) {
                            Game.NewScriptFrame();
                            if (IsActiveThreadTerminating()) return;
                        }
                        if (IsActiveThreadTerminating()) return;
                    }
                } else {
                    if (IsActiveThreadTerminating()) return;
                    CScriptGameResourceObjectMovieBase speech_movie;
                    Game.StartMovieSequence("", speech_movie);
                    CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                    if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                        seh_me.Speak(Game.GetHero(), "TEXT_QST_005_V2_FAN_BOWERSTONE_INTRO_FIRST", (ETextGroupSelectionMethod)0, false, true, false);
                        while (seh_me.IsPerformingScriptTask()) {
                            Game.NewScriptFrame();
                            if (IsActiveThreadTerminating()) return;
                        }
                        if (IsActiveThreadTerminating()) return;
                    }
                    Spoken = true;
                }
            }
        }
    }
    if (IsActiveThreadTerminating()) return;
    bool SpokenLeaving = false;
    if (ParentClass.PlayerAttackedFans) {
        if (IsActiveThreadTerminating()) return;
        if (seh_me.IsValid()) seh_me.Release();
        while (!ParentClass.FansCanLeaveNow) {
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating()) return;
        }
        if (IsActiveThreadTerminating()) return;
        if (seh_me.IsValid()) seh_me.Release();
        while (!Game.StartScriptingEntity(Me, seh_me, (EScriptAIPriority)4)) {
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating()) return;
        }
        if (IsActiveThreadTerminating()) return;
        seh_me.MoveToPosition(Game.GetThingWithScriptName("FanLeavingMarker").GetPos(), 1.0f, (EScriptEntityMoveType)1, false, true);
        while (seh_me.IsPerformingScriptTask()) {
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating()) return;
        }
        if (IsActiveThreadTerminating()) return;
        FadeOutAndKillEntity(Me, 1.0f, true, true);
    } else {
        if (IsActiveThreadTerminating()) return;
        seh_me.MoveToPosition(Game.GetThingWithScriptName("FanLeavingMarker").GetPos(), 1.0f, (EScriptEntityMoveType)0, false, true);
        while (seh_me.IsPerformingScriptTask()) {
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating()) return;
            if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
                if (IsActiveThreadTerminating()) return;
                seh_me.ClearCommands();
                if (SpokenLeaving) {
                    if (IsActiveThreadTerminating()) return;
                    CScriptGameResourceObjectMovieBase speech_movie;
                    Game.StartMovieSequence("", speech_movie);
                    CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                    if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                        seh_me.Speak(Game.GetHero(), "TEXT_QST_005_V2_FAN_BOWERSTONE_WELL_DONE_REPEAT", (ETextGroupSelectionMethod)0, false, true, false);
                        while (seh_me.IsPerformingScriptTask()) {
                            Game.NewScriptFrame();
                            if (IsActiveThreadTerminating()) return;
                        }
                        if (IsActiveThreadTerminating()) return;
                    }
                } else {
                    if (IsActiveThreadTerminating()) return;
                    {
                        CScriptGameResourceObjectMovieBase speech_movie;
                        Game.StartMovieSequence("", speech_movie);
                        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                        if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                            seh_me.Speak(Game.GetHero(), "TEXT_QST_005_V2_FAN_BOWERSTONE_WELL_DONE", (ETextGroupSelectionMethod)0, false, true, false);
                            while (seh_me.IsPerformingScriptTask()) {
                                Game.NewScriptFrame();
                                if (IsActiveThreadTerminating()) return;
                            }
                            if (IsActiveThreadTerminating()) return;
                        }
                        SpokenLeaving = true;
                    }
                }
                seh_me.MoveToPosition(Game.GetThingWithScriptName("FanLeavingMarker").GetPos(), 1.0f, (EScriptEntityMoveType)0, false, true);
            }
            if (Me.MsgIsHitBy("SCRIPT_NAME_HERO") || (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") && !Me.MsgIsHitBySpecialAbilityFrom((EHeroAbility)14, "SCRIPT_NAME_HERO"))) {
                if (IsActiveThreadTerminating()) return;
                seh_me.ClearCommands();
                if (!ParentClass.InHitCutsceneAlready) {
                    if (IsActiveThreadTerminating()) return;
                    ParentClass.InHitCutsceneAlready = true;
                    CScriptGameResourceObjectMovieBase speech_movie;
                    Game.StartMovieSequence("", speech_movie);
                    CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                    if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                        seh_me.Speak(Game.GetHero(), "TEXT_QST_005_V2_FAN_BOWERSTONE_LEAVING_HIT", (ETextGroupSelectionMethod)0, false, true, false);
                        while (seh_me.IsPerformingScriptTask()) {
                            Game.NewScriptFrame();
                            if (IsActiveThreadTerminating()) return;
                        }
                        if (IsActiveThreadTerminating()) return;
                    }
                    ParentClass.InHitCutsceneAlready = false;
                }
                seh_me.MoveToPosition(Game.GetThingWithScriptName("FanLeavingMarker").GetPos(), 1.0f, (EScriptEntityMoveType)1, false, true);
            }
        }
        if (IsActiveThreadTerminating()) return;
        FadeOutAndKillEntity(Me, 1.0f, true, true);
    }
}
namespace {
typedef NScript::CQ_ArenaHoldingScriptScript AH;
typedef CCountedPointer<CEntityScriptBase> (FABLE_FASTCALL *AllocFn2)(AH&, CScriptDataBase*, const CScriptThing&);
AllocFn2 GetAllocOakvaleFan() { return &AH::COakvaleFan::Alloc; }
AllocFn2 GetAllocBowerstoneFan() { return &AH::CBowerstoneFan::Alloc; }
}
