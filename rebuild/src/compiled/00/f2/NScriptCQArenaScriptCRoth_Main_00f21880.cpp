// NScript::CQ_ArenaScript::CRoth::Main() -- Roth in the arena cells: waits out the intro, wanders round RothPoint, plays the "Roth wimp" cut scene with the round's gold line when PlayerLeaving is set, nags the hero to come on once the arena is open (MAS_CELLS_PRE_ARENA_NORMAL_GO), answers talk with the pre/post-Cham chat or the six hints, and heals off hero hits
// Leaf: ?Main@CRoth@CQ_ArenaScript@NScript@@EAEXXZ
// Identity: Ego_r.pdb register_scripts.obj 0x00CF5970 + FableWin.pdb 0x03655C30 ?Main@CRoth@CQ_ArenaScript@NScript@@EAEXXZ (private virtual);
//   retail entity vtable 0x012F8F98 slot 1 = 0x00F21880 (its only .rdata reference, 0x012F8F9C), stored by the landed Alloc 0x00F14560;
//   Anniversary RTTI agrees (labels: wave3 TLC registration, "Roth" registered in 0x00F0FB70).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00F21880, 5364 bytes incl. the two jump tables at 0x00F22D48 (GoldMultiplier 0..4) and 0x00F22D5C
//   (HintNumber 0..5); no EH frame.
// Callees: CEntityScriptBase::IsActiveThreadTerminating 0x00F35B30; CBaseObject 0x0099A380 / ~ 0x0099A430 (seh_me ctor, and the expanded
//   ~seh_me at the natural exit); ScriptedThingBase ctor 0x007E72A0 (seh_hero), IsValid 0x00CD23B9, Release 0x00CD2770, ClearCommands
//   0x007E7360, Speak 0x007E7390, IsPerformingScriptTask 0x007E7450, GetScriptThing 0x007E7490, dtor 0x007E74D0; cast map ctor 0x00CDBF70 /
//   operator[] 0x00CD3D2E / ~ 0x00CDBFB0, STB operator= 0x008ABD10, text map ctor 0x009AC2D0 / operator[] 0x009AC700 / ~ 0x009AC310,
//   CCharString operator=(const char*) 0x0099EFE0; RunCutsceneMacro 0x00CBFB7D and IsDistanceBetweenThingsUnder 0x00CBE2FF (__fastcall);
//   MovieBase ctor 0x006E7B60 / dtor 0x006E7B80; CWideScreenMagicPauseEntities 0x00CBE09A (dtor expanded: PauseAllNonScriptedEntities);
//   CScriptThing copy 0x004ABE90 (later by-value arguments; the first ones expanded) / ~ 0x004AA840; CTimer ~ 0x00CD4470 (the cold exits;
//   RegisterTimer / SetTimer / GetTimer / DeregisterTimer otherwise expanded through pDSTGame 0x0143E8F8); operator delete 0x00BFE9BC.
// Layout: engine/CQ_ArenaScript.h (CRoth: ParentClass +0x14, PMasterData +0x18, EarlyTalk +0x1C, ChamTalk +0x1D, HintNumber +0x20;
//   CQ_ArenaScript: ArenaState +0xA4, GoldMultiplier +0xB0, InHitCutsceneAlready +0xBC, PlayerLeaving +0xCC).
// Shape: the generated `if (false) {} else for (;; NewScriptFrame()) { T; ... } T;` of the FableWin donor (0x03655FE8: `xor ecx,ecx; je`
//   round a for(;;) whose exit runs the trailing T check); the folded constant arm makes c2 rate the whole loop colder, which is what
//   keeps the seh_hero ctor and the later CTimer exits out of line as retail has them (without it: 5428 bytes, seh_hero expanded).
//   The four Speak blocks are the GetHealth > 0 guarded SPEAK pattern of the landed CArenaCellDoorGuard::Main 0x00F17C70.
// Local names (descriptive; FableWin BPREL records not read): WanderTimer, WanderState, seh_me, seh_hero, mymap, say, movie,
//   speech_movie, conversation.
#define FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_ASSIGNMENT
#define FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_COPY
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY                    // 0x00CD344A
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#include "engine/EHeroAbility.h"
#include "engine/EScriptingStateGroups.h"
#include "engine/ETextGroupSelectionMethod.h"
#include "engine/C3DVector.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#include "engine/CQ_ArenaScript.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/CTimer.h"
#include "engine/fable_script_distance.h"
#include "engine/TRetVoid.h"
#include "stlport/fable_map.h"
enum EScriptAIPriority { SCRIPT_AI_PRIORITY_LOWEST=0, SCRIPT_AI_PRIORITY_LOW=1, SCRIPT_AI_PRIORITY_MEDIUM=2, SCRIPT_AI_PRIORITY_HIGH=3, SCRIPT_AI_PRIORITY_HIGHEST=4 };
extern CGameScriptInterfaceBase* pDSTGame;   // 0x0143E8F8 ?pDSTGame@@3PAVCGameScriptInterfaceBase@@A
void FABLE_FASTCALL RunCutsceneMacro(const CCharString&, std::map<CCharString,CScriptGameResourceObjectScriptedThingBase>&, std::map<CCharString,bool>*, std::map<CCharString,CCharString>*, bool, bool);   // 0x00CBFB7D
inline CScriptThing::~CScriptThing() { }
inline CTimer::CTimer() : TimerIndex(pDSTGame->RegisterTimer()) { }
inline CTimer::~CTimer() { pDSTGame->DeregisterTimer(TimerIndex); }
FABLE_FORCEINLINE CTimer& CTimer::operator=(long time) { pDSTGame->SetTimer(TimerIndex, time); return *this; }
FABLE_FORCEINLINE long CTimer::GetTime() const { return pDSTGame->GetTimer(TimerIndex); }
#define RH_T if (IsActiveThreadTerminating()) return _Fail_Val.Return()
#define RH_START_SCRIPTING(thing, seh) \
    if (seh.IsValid()) seh.Release(); \
    while (!Game->StartScriptingEntity(thing, seh, SCRIPT_AI_PRIORITY_HIGHEST)) { \
        Game->NewScriptFrame(); \
        RH_T; \
    } \
    RH_T
#define RH_SPEAK(key) \
    if (Game->GetHealth(seh_me.GetScriptThing()) > 0.0f) { \
        seh_me.Speak(Game->GetHero(), key, GROUP_SELECT_NONE, false, true, false); \
        while (seh_me.IsPerformingScriptTask()) { \
            Game->NewScriptFrame(); \
            RH_T; \
        } \
        RH_T; \
    }

void NScript::CQ_ArenaScript::CRoth::Main()
{
    TRetVoid _Fail_Val;
    CScriptGameResourceObjectScriptedThingBase seh_me;
    Game->EntitySetInFaction(Me, "FACTION_HERO");
    Game->EntitySetAsKillable(Me, false, false);
    Game->EntitySetAsToAddToComboMultiplierWhenHit(Me, false);
    while (ParentClass.ArenaState == MAS_CELLS_PRE_ARENA_INTRO) {
        Game->NewScriptFrame();
        RH_T;
    }
    RH_T;
    Game->SetCreatureBrain(Me, "BRAIN_PASSIVE_OVERRIDE");
    Game->SetWanderCentrePoint(Me, Game->GetThingWithScriptName("RothPoint").GetPos());
    Game->SetWanderMinDistance(Me, 0.0f);
    Game->SetWanderMaxDistance(Me, 4.0f);
    Game->SetScriptingStateGroup(Me, ESSG_WANDER_NEAR);
    Game->SetThingHasInformation(Me, false, true, false);
    CTimer WanderTimer;
    long WanderState = 0;
    if (false) {} else for (;; Game->NewScriptFrame()) {
        RH_T;
        if (ParentClass.PlayerLeaving) {
            RH_T;
            Game->SetQuestCardObjective(Game->GetActiveQuestName(), "TEXT_QUEST_ARENA_OBJECTIVE_05", "Arena", "KnotholeGlade");
            RH_START_SCRIPTING(Me, seh_me);
            CScriptGameResourceObjectScriptedThingBase seh_hero;
            RH_START_SCRIPTING(Game->GetHero(), seh_hero);
            std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> mymap;
            mymap["Hero"] = seh_hero;
            mymap["Roth"] = seh_me;
            std::map<CCharString, CCharString> say;
            switch (ParentClass.GoldMultiplier) {
            case 0:
            case 1:
                say["$SAY"] = "TEXT_QST_005_V2_ARENA_ROTH_SHORT_ARENA";
                break;
            case 2:
            case 3:
                say["$SAY"] = "TEXT_QST_005_V2_ARENA_ROTH_MIDDLE_ARENA";
                break;
            case 4:
                say["$SAY"] = "TEXT_QST_005_V2_ARENA_ROTH_GOOD_ARENA";
                break;
            default:
                say["$SAY"] = "TEXT_QST_005_V2_ARENA_ROTH_EXCELLENT_ARENA";
                break;
            }
            CScriptGameResourceObjectMovieBase movie;
            Game->StartMovieSequence("", movie);
            CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
            Game->FixMovieSequenceCamera(true);
            RunCutsceneMacro("CS_ARENA_ROTHWIMP", mymap, 0, &say, false, true);
            Game->FixMovieSequenceCamera(false);
            ParentClass.PlayerLeaving = false;
            EarlyTalk = true;
            ChamTalk = true;
            if (seh_me.IsValid()) seh_me.Release();
        }
        if (ParentClass.ArenaState == MAS_CELLS_PRE_ARENA_NORMAL_GO) {
            RH_T;
            if (WanderState == 2) {
                RH_T;
                if (IsDistanceBetweenThingsUnder(Me, Game->GetHero(), 5.0f)) {
                    RH_T;
                    long conversation = Game->AddNewConversation(Me, false, false);
                    Game->AddPersonToConversation(conversation, Game->GetHero());
                    Game->AddLineToConversation(conversation, "TEXT_QST_005_V2_ARENA_ROTH_COME_ON", false, Me, Game->GetHero());
                    WanderState = 1;
                    WanderTimer = 10;
                    Game->SetWanderCentrePoint(Me, Game->GetThingWithScriptName("RothPoint").GetPos());
                } else {
                    RH_T;
                    if (WanderTimer.GetTime() <= 0) {
                        RH_T;
                        Game->SetWanderCentrePoint(Me, Game->GetHero().GetPos());
                        WanderTimer = 3;
                    }
                }
            } else {
                RH_T;
                if (WanderTimer.GetTime() <= 0 && WanderState == 1) {
                    RH_T;
                    Game->SetWanderCentrePoint(Me, Game->GetHero().GetPos());
                    WanderState = 2;
                    WanderTimer = 3;
                } else if (WanderState == 0) {
                    RH_T;
                    WanderTimer = 10;
                    WanderState = 1;
                }
            }
        }
        if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
            RH_T;
            RH_START_SCRIPTING(Me, seh_me);
            if (seh_me.IsPerformingScriptTask()) {
                RH_T;
                seh_me.ClearCommands();
            }
            {
            CScriptGameResourceObjectMovieBase speech_movie;
            Game->StartMovieSequence("", speech_movie);
            CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
            if (ParentClass.ArenaState == MAS_CELLS_PRE_ARENA_NORMAL && !EarlyTalk) {
                RH_T;
                RH_SPEAK("TEXT_QST_005_V2_ARENA_ROTH_FIRST_CHAT_PRE_CHAM");
                EarlyTalk = true;
            } else if (ParentClass.ArenaState == MAS_CELLS_PRE_ARENA_NORMAL_GO && !ChamTalk) {
                RH_T;
                RH_SPEAK("TEXT_QST_005_V2_ARENA_ROTH_FIRST_CHAT_POST_CHAM");
                ChamTalk = true;
            } else {
                RH_T;
                switch (HintNumber) {
                case 0:
                    RH_SPEAK("TEXT_QST_005_V2_ARENA_ROTH_FIRST_HINT");
                    ++HintNumber;
                    break;
                case 1:
                    RH_SPEAK("TEXT_QST_005_V2_ARENA_ROTH_SECOND_HINT");
                    ++HintNumber;
                    break;
                case 2:
                    RH_SPEAK("TEXT_QST_005_V2_ARENA_ROTH_THIRD_HINT");
                    ++HintNumber;
                    break;
                case 3:
                    RH_SPEAK("TEXT_QST_005_V2_ARENA_ROTH_FOURTH_HINT");
                    ++HintNumber;
                    break;
                case 4:
                    RH_SPEAK("TEXT_QST_005_V2_ARENA_ROTH_FIFTH_HINT");
                    ++HintNumber;
                    break;
                case 5:
                    RH_SPEAK("TEXT_QST_005_V2_ARENA_ROTH_SIXTH_HINT");
                    HintNumber = 4;
                    break;
                }
            }
            }
            if (seh_me.IsValid()) seh_me.Release();
        } else if (Me.MsgIsHitBy("SCRIPT_NAME_HERO") || (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") && !Me.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO"))) {
            RH_T;
            RH_START_SCRIPTING(Me, seh_me);
            if (seh_me.IsPerformingScriptTask()) {
                RH_T;
                seh_me.ClearCommands();
            }
            if (!ParentClass.InHitCutsceneAlready) {
                RH_T;
                ParentClass.InHitCutsceneAlready = true;
                CScriptGameResourceObjectMovieBase speech_movie;
                Game->StartMovieSequence("", speech_movie);
                CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
                RH_SPEAK("TEXT_QST_005_V2_ARENA_ROTH_ATTACKED");
                Game->ModifyThingHealth(Me, 10000.0f, false);
                Game->EntitySetThingAsAllyOfThing(Me, Game->GetHero());
                Game->EntitySetThingAsAllyOfThing(Game->GetHero(), Me);
                ParentClass.InHitCutsceneAlready = false;
            }
            if (seh_me.IsValid()) seh_me.Release();
        }
    }
    RH_T;
}
