// NScript::CQ_HobbeCaveScript::CJames::Main() -- the boy James of the Hobbe Cave quest: caged, he shouts for help when the hero is near (timer 7) and talks through the bars until the nymph lets him go; then he follows the hero (health bar unless the nymph is angry); once the Greatwood guide boy is found he follows the boy, stopping to call the hero when the hero falls behind, running or walking to keep up, and answering the guide's WaitForJamesReleased handshake; at Granny's house he plays the outro, waits for the mission to succeed, walks in and away, and fades out
// Leaf: ?Main@CJames@CQ_HobbeCaveScript@NScript@@EAEXXZ
// Inline-budget: the CIsThingAlive temporary's dtor is FABLE_FORCEINLINE under `#pragma inline_depth(1)` (retail expands it at 0x00D95954: the vptr
//   store, then the out-of-line ~CScriptThing 0x004AA840 call), the landed idiom of 0x00D93C30 CNymph::Main / 0x00D92940 CGranny::Main; the
//   CSpawnedFunc1<CQ_HobbeCaveScript,CScriptThing> ctor specialization is FABLE_FORCEINLINE under `#pragma inline_depth(0)` (retail expands it at
//   0x00D95A83..0x00D95AA0: the CSpawnedFuncBase ctor 0x00CDD450 call, the vptr 0x012D613C, Func 0x00D97170 and PClass stores, and CALLS the
//   nested Par1 copy 0x004ABE90 at 0x00D95AA0); CTimer operator= / GetTime FABLE_FORCEINLINE as the landed 0x00D973D0 CBanditSacrifice::Main.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D95910, 6238 bytes (`ret` at 0x00D9716D, int3 to the next start 0x00D97170), private virtual thiscall
//   (entity vtable 0x012D5A1C slot 1, at 0x012D5A20), frame 0x108, no EH frame.
// Identity: Ego_r.pdb 0x00DBE670 + FableWin.pdb 0x037D0E10 ?Main@CJames@CQ_HobbeCaveScript@NScript@@EAEXXZ; slot 1 of the vtable 0x012D5A1C the
//   retail Alloc 0x00D8FFA0 stores (0 ??_G 0x00D900B0, 2 Init 0x00D900E0, 3 GetParentScript 0x00D90040, 4 CEntityScriptBase::OnPersist
//   0x00CDEBC0, 5 OnPredicateFail 0x00D90050).
// Layout: Ego_r.pdb CJames (40 bytes): ParentClass +0x14, PMasterData +0x18, JamesHealthID +0x1C, ShoutForHelp +0x20 (CTimer),
//   ReachedGrannysHouse +0x24 (header opt-in FABLE_RETAIL_CQ_HOBBECAVESCRIPT_CJAMES_MAIN). Quest members as engine/CQ_HobbeCaveScript.h.
// Shape (FableWin 0x037D0E10, Debug): the statement order of the donor throughout. Where the donor fixes an otherwise free choice:
//   - the region-loaded block calls SetEntityAsRegionFollowing(hero, Me, true) at the end of BOTH arms (FableWin 0x037D25C7 and 0x037D26B6);
//     retail tail-merges the two calls into one, but the two-call source is what gives retail's register allocation (the handshake
//     constant 3 kept in ebp across the whole guide loop: 0x00D96388 / 0x00D967EC / 0x00D9697F / 0x00D96D95). Written once after the
//     if/else, the build is 6222 bytes with the constant in ebx at the handshake only;
//   - the waits are `while (!(condition))` (donor `xor eax,eax; cmp; sete` at 0x037D30FB for the handshake and `neg; sbb; add 1` at 0x037D13CF /
//     0x037D1A35 / 0x037D3F20 / 0x037D4202 for the negated tests): JA_WAIT_UNTIL;
//   - the two final walks are the move-to-position block of the landed siblings 0x00E07640 / 0x00E055B0 (donor 0x037D3DD0 / 0x037D40B4:
//     float range 0, the position copy, move type 1, `range + 2.0` in double);
//   - the hero-behind test is one x87 expression `me < hero` (donor 0x037D32E4..0x037D3340, a qword temporary; the landed 0x00E07640 / 0x00E0F8A0);
//   - the near / far arms of the guide loop are `if (near(9) || !heroBehind) { ... } else { ... }` in donor order (0x037D3381 / 0x037D338C,
//     0x037D341F / 0x037D342A); VC7.1 emits the same code for either order.
// Local names: seh_me / seh_Hero / mymap / speech_movie / PauseMyEntitiesPlease as the landed script rows; cage, region, boy, foundBoy, waiting,
//   heroBehind, running, conversation, inHouse, jamesLeaves, local_range / local_position / local_movetype and the JA_ macro names are descriptive
//   (the script macros of the original source are not in any PDB).
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CRGBCOLOUR
// Map of the scene things (map<CCharString,CScriptGameResourceObjectScriptedThingBase>): _M_erase 0x00CD344A and operator[] 0x00CD3D2E are declared only, so the row calls the one body that Fable.exe has (size code; _M_erase calls ~pair 0x00CD27B4).
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_EMPTY_SCRIPT_ALIVE_CTOR_PASS31
#define FABLE_RETAIL_CQ_HOBBECAVESCRIPT_CJAMES_MAIN
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_CQ_PRISONRACESCRIPT_GUARD_PASS27
#define FABLE_RETAIL_SCRIPT_GETDISTANCEBETWEENTHINGS
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CSPAWNEDFUNC1_CALL_PROCESS_PASS33
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CQ_HobbeCaveScript.h"
#include "engine/EScriptEntityMoveType.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/CIsThingAlive.h"
#include "engine/CTimer.h"
#include "engine/CRGBColour.h"
#include "engine/CSpawnedFunc1.h"
#include "engine/fable_script_distance.h"
#include "engine/fable_script_fade.h"
#include "engine/TRetVoid.h"
#include "stlport/fable_map.h"
enum EScriptAIPriority { SCRIPT_AI_PRIORITY_LOWEST=0, SCRIPT_AI_PRIORITY_LOW=1, SCRIPT_AI_PRIORITY_MEDIUM=2, SCRIPT_AI_PRIORITY_HIGH=3, SCRIPT_AI_PRIORITY_HIGHEST=4 };
enum ETextGroupSelectionMethod { GROUP_SELECT_NONE=0, GROUP_SELECT_RANDOM=1, GROUP_SELECT_RANDOM_NO_REPEAT=2, GROUP_SELECT_SEQUENTIAL=3, GROUP_SELECT_FIRST_ONLY=4 };
extern CGameScriptInterfaceBase* pDSTGame;   // 0x0143E8F8 ?pDSTGame@@3PAVCGameScriptInterfaceBase@@A
void FABLE_FASTCALL RunCutsceneMacro(const CCharString&, std::map<CCharString,CScriptGameResourceObjectScriptedThingBase>&, std::map<CCharString,bool>*, std::map<CCharString,CCharString>*, bool, bool);   // 0x00CBFB7D
inline CScriptThing::~CScriptThing() { }
#pragma inline_depth(1)
FABLE_FORCEINLINE NScript::CIsThingAlive::~CIsThingAlive() { }
#pragma inline_depth()
#pragma inline_depth(0)
template <> FABLE_FORCEINLINE CSpawnedFunc1<NScript::CQ_HobbeCaveScript,CScriptThing>::CSpawnedFunc1(
    const CCharString& name, unsigned long id, NScript::CQ_HobbeCaveScript* pclass,
    void (NScript::CQ_HobbeCaveScript::*func)(CScriptThing), CScriptThing par1)
    : CSpawnedFuncBase(name,id),Func(func),PClass(pclass),Par1(par1) {}
#pragma inline_depth()
inline const C3DVector& CScriptThing::GetPos() const { const CScriptThing* imp = PImp.Data; if (imp == 0) return NullCoord; return imp->GetPos(); }
inline CTimer::CTimer() : TimerIndex(pDSTGame->RegisterTimer()) { }
inline CTimer::~CTimer() { pDSTGame->DeregisterTimer(TimerIndex); }
FABLE_FORCEINLINE CTimer& CTimer::operator=(long time) { pDSTGame->SetTimer(TimerIndex, time); return *this; }
FABLE_FORCEINLINE long CTimer::GetTime() const { return pDSTGame->GetTimer(TimerIndex); }
#define JA_T if (IsActiveThreadTerminating()) return _Fail_Val.Return()
#define JA_START_SCRIPTING(thing, seh, priority) \
    if (seh.IsValid()) seh.Release(); \
    while (!Game->StartScriptingEntity(thing, seh, priority)) { \
        Game->NewScriptFrame(); \
        JA_T; \
    } \
    JA_T
#define JA_WAIT_UNTIL(condition) \
    while (!(condition)) { \
        Game->NewScriptFrame(); \
        JA_T; \
    }
#define JA_MOVE_TO_POSITION(thing, range, movetype) { \
        float local_range = range; \
        C3DVector local_position = (thing).GetPos(); \
        EScriptEntityMoveType local_movetype = movetype; \
        while (IsDistanceFromThingToPositionOver(seh_me.GetScriptThing(), local_position, local_range + 2.0)) { \
            Game->NewScriptFrame(); \
            JA_T; \
            seh_me.MoveToPosition(local_position, local_range, local_movetype, false, true); \
            JA_WAIT_UNTIL(!seh_me.IsPerformingScriptTask()); \
            JA_T; \
        } \
        JA_T; \
    }
#define JA_HEALTH_BAR \
    if (ParentClass->NymphAngry) { \
        JA_T; \
        Game->DisplayQuestInfo(true); \
        JamesHealthID = Game->AddQuestInfoBarHealth(Me, CRGBColour(255, 0, 0), "HUD_QUEST_ICON_GRANDSON", 1.0f); \
    }
#define JA_SHOUT \
    if (ShoutForHelp.GetTime() == 0 && IsDistanceBetweenThingsUnder(Me, Game->GetHero(), 40.0f)) { \
        JA_T; \
        ShoutForHelp = 7; \
        long conversation = Game->AddNewConversation(Me, false, false); \
        Game->AddPersonToConversation(conversation, Game->GetHero()); \
        Game->AddLineToConversation(conversation, "TEXT_QST_036_JAMES_SHOUTS_FOR_HELP", false, Me, Game->GetHero()); \
    }

void NScript::CQ_HobbeCaveScript::CJames::Main()
{
    TRetVoid _Fail_Val;
    SetPredicate(CIsThingAlive(Me));
    Game->NewScriptFrame();
    JA_T;
    CScriptGameResourceObjectScriptedThingBase seh_me;
    JA_START_SCRIPTING(Me, seh_me, SCRIPT_AI_PRIORITY_HIGHEST);
    Game->MiniMapAddMarker(Me, "HUD_ORB_GREEN_SMALL");
    ParentClass->AddSpawnedFunction(new CSpawnedFunc1<CQ_HobbeCaveScript, CScriptThing>(CCharString("ParentClass.") + CCharString("CheckJamesKilled"), 0, ParentClass, &CQ_HobbeCaveScript::CheckJamesKilled, Me), CCharString(""));
    CScriptThing cage = Game->CreateEffect("NYMPH_CAGE_IDLE", Me.GetPos(), "", 0.0f, false, false);
    Game->ActivateQuest("Q_HobbeCaveBarrier");
    while (!ParentClass->DoneIntro && !ParentClass->ReleaseBrat) {
        Game->NewScriptFrame();
        JA_T;
        if (ParentClass->BratInCutscene) {
            JA_T;
            seh_me.Release();
            JA_WAIT_UNTIL(!ParentClass->BratInCutscene);
            JA_T;
            JA_START_SCRIPTING(Me, seh_me, SCRIPT_AI_PRIORITY_HIGHEST);
        } else JA_SHOUT
    }
    JA_T;
    JA_HEALTH_BAR
    while (!ParentClass->ReleaseBrat) {
        Game->NewScriptFrame();
        JA_T;
        if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
            JA_T;
            CScriptGameResourceObjectMovieBase speech_movie;
            Game->StartMovieSequence("", speech_movie);
            CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
            if (Game->GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                seh_me.Speak(Game->GetHero(), "TEXT_QST_036_JAMES_SPEAKS_WHILE_IMPRISONED_10", GROUP_SELECT_NONE, false, true, false);
                JA_WAIT_UNTIL(!seh_me.IsPerformingScriptTask());
                JA_T;
            }
        } else JA_SHOUT
        JA_HEALTH_BAR
    }
    JA_T;
    ParentClass->HobbesToSpawn = 8;
    Game->SetQuestCardObjective(Game->GetActiveQuestName(), "TEXT_QUEST_HOBBE_CAVE_OBJECTIVE_04", "GrannysHouse", "Greatwood");
    Game->RemoveThing(cage, false, true);
    Game->DeactivateQuest("Q_HobbeCaveBarrier", 0);
    Game->CreateEffect("NYMPH_CAGE_FADE", Me.GetPos(), "", 0.0f, false, false);
    Game->SetIsPushableByHero(Me, true);
    Game->SetIsThingForcePushable(Me, true);
    Game->EntitySetAsRespondToHit(Me, true);
    Game->EntitySetAsDamageable(Me, true);
    Game->EntitySetAsKillable(Me, true, true);
    Game->EntitySetAsToAddToComboMultiplierWhenHit(Me, true);
    Game->Pause(0.4f);
    if (!ParentClass->BratReturned) {
        JA_T;
        Game->EntityFollowThing(Me, Game->GetHero(), 1.0f, true);
        Game->SetEntityAsRegionFollowing(Game->GetHero(), Me, true);
        Game->EntitySetOpinionReactionsEnabled(Me, false);
        seh_me.Release();
        if (!ParentClass->NymphAngry) {
            JA_T;
            Game->DisplayQuestInfo(true);
            JamesHealthID = Game->AddQuestInfoBarHealth(Me, CRGBColour(255, 0, 0), "HUD_QUEST_ICON_GRANDSON", 1.0f);
        }
        Game->Pause(3.0f);
        Game->EntitySetOpinionReactionsEnabled(Me, true);
    }
    CCharString region;
    CScriptThing boy;
    bool foundBoy = false;
    while (!ParentClass->BratReturned) {
        Game->NewScriptFrame();
        JA_T;
        if (Game->MsgOnRegionLoaded(region)) {
            JA_T;
            boy = Game->GetThingWithScriptName("BoyLeadsHero");
            if (boy.IsAlive()) {
                JA_T;
                Game->EntityStopFollowing(Me);
                Game->SetEntityAsRegionFollowing(Game->GetHero(), Me, true);
            } else {
                JA_T;
                seh_me.Release();
                Game->EntityFollowThing(Me, Game->GetHero(), 1.0f, true);
                Game->SetEntityAsRegionFollowing(Game->GetHero(), Me, true);
            }
        }
        if (!ReachedGrannysHouse && Game->IsRegionLoaded("GrannysHouse")) {
            JA_T;
            ReachedGrannysHouse = true;
            Game->SheatheHeroWeapons();
            Game->EntityTeleportToThing(Me, Game->GetThingWithScriptName("M_JamesJamesOutro"), false);
            Game->EntityTeleportToThing(Game->GetHero(), Game->GetThingWithScriptName("M_HeroJamesOutro"), false);
            JA_START_SCRIPTING(Me, seh_me, SCRIPT_AI_PRIORITY_HIGHEST);
            CScriptGameResourceObjectMovieBase speech_movie;
            Game->StartMovieSequence("", speech_movie);
            CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
            std::map<CCharString,CScriptGameResourceObjectScriptedThingBase> mymap;
            CScriptGameResourceObjectScriptedThingBase seh_Hero;
            Game->StartScriptingEntity(Game->GetHero(), seh_Hero, SCRIPT_AI_PRIORITY_HIGHEST);
            mymap["James"] = seh_me;
            mymap["Hero"] = seh_Hero;
            RunCutsceneMacro("CS_HOBBE_CAVE_JAMES_OUTRO", mymap, 0, 0, false, true);
            boy = Game->GetThingWithScriptName("BoyLeadsHero");
        }
        if (!foundBoy && Game->IsRegionLoaded("Greatwood")) {
            JA_T;
            boy = Game->GetThingWithScriptName("BoyLeadsHero");
            foundBoy = true;
        }
        if (boy.IsAlive()) {
            JA_T;
            JA_START_SCRIPTING(Me, seh_me, SCRIPT_AI_PRIORITY_HIGHEST);
            bool waiting = false;
            bool heroBehind = false;
            bool running = false;
            seh_me.ClearCommands();
            seh_me.MoveToPosition(boy.GetPos(), 1.0f, ENTITY_MOVE_RUN, false, true);
            while (boy.IsAlive() && IsDistanceBetweenThingsOver(Me, boy, 2.0f)) {
                Game->NewScriptFrame();
                JA_T;
                if (ParentClass->WaitForJamesReleased == 1) {
                    JA_T;
                    seh_me.Release();
                    ParentClass->WaitForJamesReleased = 2;
                    JA_WAIT_UNTIL(ParentClass->WaitForJamesReleased == 3);
                    JA_T;
                    JA_START_SCRIPTING(Me, seh_me, SCRIPT_AI_PRIORITY_HIGHEST);
                }
                heroBehind = GetDistanceBetweenThings(Me, boy) < GetDistanceBetweenThings(Game->GetHero(), boy);
                if (IsDistanceBetweenThingsUnder(Me, Game->GetHero(), 9.0f) || !heroBehind) {
                    JA_T;
                    if (IsDistanceBetweenThingsUnder(Me, Game->GetHero(), 6.5f) || !heroBehind) {
                        JA_T;
                        if (!running) {
                            JA_T;
                            seh_me.ClearCommands();
                            seh_me.MoveToPosition(boy.GetPos(), 1.0f, ENTITY_MOVE_RUN, false, true);
                            running = true;
                        }
                    } else {
                        if (IsDistanceBetweenThingsUnder(Me, Game->GetHero(), 8.0f)) {
                            JA_T;
                            if (running) {
                                JA_T;
                                seh_me.ClearCommands();
                                seh_me.MoveToPosition(boy.GetPos(), 1.0f, ENTITY_MOVE_WALK, false, true);
                                running = false;
                            }
                        }
                    }
                    waiting = false;
                } else {
                    JA_T;
                    seh_me.ClearCommands();
                    seh_me.ClearAllActions();
                    if (!waiting && heroBehind) {
                        JA_T;
                        Game->EntitySetFacingAngleTowardsThing(Me, Game->GetHero(), false);
                        long conversation = Game->AddNewConversation(Me, false, false);
                        Game->AddPersonToConversation(conversation, Game->GetHero());
                        Game->AddLineToConversation(conversation, boy.GetDataString(), false, Me, Game->GetHero());
                        Game->Pause(1.0f);
                        waiting = true;
                    }
                }
            }
            JA_T;
            long conversation = Game->AddNewConversation(Me, false, false);
            Game->AddPersonToConversation(conversation, Game->GetHero());
            Game->AddLineToConversation(conversation, boy.GetDataString() + "_REACHED_EXIT", false, Me, Game->GetHero());
            boy = CScriptThing();
        }
    }
    JA_T;
    Game->EntityStopFollowing(Me);
    Game->SetEntityAsRegionFollowing(Game->GetHero(), Me, false);
    Game->RemoveQuestInfoElement(JamesHealthID);
    JA_WAIT_UNTIL(ParentClass->MissionSucceeded);
    JA_T;
    CScriptThing inHouse = Game->GetThingWithScriptName("M_InHouse");
    CScriptThing jamesLeaves = Game->GetThingWithScriptName("M_JamesLeaves");
    JA_START_SCRIPTING(Me, seh_me, SCRIPT_AI_PRIORITY_HIGHEST);
    JA_MOVE_TO_POSITION(inHouse, 0.0f, ENTITY_MOVE_RUN);
    Game->Pause(5.0f);
    JA_MOVE_TO_POSITION(jamesLeaves, 0.0f, ENTITY_MOVE_RUN);
    FadeOutAndKillEntity(Me, 1.0f, true, true);
}
