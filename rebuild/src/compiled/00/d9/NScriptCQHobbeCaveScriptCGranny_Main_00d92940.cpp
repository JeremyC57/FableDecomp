// NScript::CQ_HobbeCaveScript::CGranny::Main() -- Granny in Hobbe Cave quest: alive-predicate, scripted, the house and door looked up (door persistent), a green minimap orb on her; until the boy is back: wait for the hero to use her door (or, once the boy is released and alive, wait outside on the doorstep facing the hero until he talks to her); first time the intro cut scene (the no-key variant when the hero lacks the hexagon door key) and the quest objective; later the repeat / second-time line at the door, or, when the boy James is alive, the outro, which marks the boy returned and the mission succeeded; afterwards she becomes an ordinary villager (pushable, hittable, killable, marryable) and watches James walk home, commenting while he approaches, reaches and leaves the house
// Inline-budget: `#pragma auto_inline(off)` keeps CCountedPointer<CScriptGameResourceObjectMovieBase>::~CCountedPointer out of line (retail calls 0x006E7AB0 inside the expanded movie dtors at 0x00D93134 / 0x00D934F7; the landed idiom of 0x00D524A0 / 0x00E801A0 / 0x00D4DEA0); the CIsThingAlive temporary's dtor is FABLE_FORCEINLINE under `#pragma inline_depth(1)` (retail expands it at 0x00D92984: the vptr store, then the out-of-line ~CScriptThing 0x004AA840 call), the shape of the header's FABLE_RETAIL_MINION_GUARD_CHATTER_PASS29 block (landed 0x00DA71E0).
// Leaf: ?Main@CGranny@CQ_HobbeCaveScript@NScript@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D92940, 4842 bytes (`ret` at 0x00D93C29, next start 0x00D93C30), private virtual thiscall (entity vtable 0x012D59E8 slot 1), frame 0x11C, no EH frame.
// Identity: Ego_r.pdb 0x00DBAA20 (register_scripts.obj) + FableWin.pdb 0x037C8880 ?Main@CGranny@CQ_HobbeCaveScript@NScript@@EAEXXZ; slot 1 of the vtable 0x012D59E8 the landed
//   Alloc 0x00D8FC70 stores (0 ??_G 0x00D8FD70, 2 Init 0x00D8FD90, 3 GetParentScript 0x00D8FD10, 4 OnPersist 0x00D91DA0, 5 OnPredicateFail 0x00D8FD20).
// Layout: Ego_r.pdb CGranny (40 bytes): IntroducedMyself +0x1C, TimesTalkedTo +0x20, WaitingOutside +0x24 (header opt-in FABLE_RETAIL_CQ_HOBBECAVESCRIPT_CGRANNY_MAIN);
//   quest MissionSucceeded +0x4B, ReleaseBrat +0x4F, BratReturned +0x50 (engine/CQ_HobbeCaveScript.h).
// Callees: interface slots 7 NewScriptFrame, 8 StartScriptingEntity, 70 GetHero, 72 GetThingWithScriptName, 87-90 (pDSTGame timers), 184 IsObjectInThingsPossession,
//   206 EntitySetAsMarryable, 235 EntitySetAsAllowedToFollowHero, 264 GetHealth, 296 SetQuestCardObjective, 350 MiniMapAddMarker, 352 MiniMapRemoveMarker,
//   360 SetThingHasInformation, 361 ClearThingHasInformation, 364-366 conversations, 368 IsConversationActive, 370 StartMovieSequence, 371 FixMovieSequenceCamera,
//   376 Pause, 379 PauseAllNonScriptedEntities, 417 CameraResetToViewBehindHero, 425 OpenDoor, 426 CloseDoor, 472 EntityTeleportToThing, 475 EntitySetFacingAngleTowardsThing,
//   477 SetThingPersistent, 498 EntityForceToLookAtThing, 501 EntityResetForceToLookAt, 515-517 / 526 the EntitySetAs* flags, 655 GetActiveQuestName, 745 SetIsThingForcePushable,
//   844 SetIsPushableByHero (ghidra_out/cgsi_slots_aligned.tsv); CScriptThing slots 20 MsgIsUsedBy / 75 IsAlive (inline through PImp on the door; IsAlive 0x004AB130 out of
//   line on James, virtual on the GetThingWithScriptName temporaries), 27 MsgIsTalkedToBy; CScriptThing copy 0x004ABE90 / ~ 0x004AA840; SetPredicate 0x00F35B10;
//   STB IsValid / Release / ~ / operator= / Speak / GetScriptThing / IsPerformingScriptTask; movie dtor 0x006E7B80 / 0x006E7AB0; CTimer 0x00CD4450 / 0x00CD4470;
//   map ctor 0x00CDBF70 / operator[] 0x00CD3D2E / dtor 0x00CDBFB0; RunCutsceneMacro 0x00CBFB7D; IsDistanceBetweenThingsUnder 0x00CBE2FF; IsActiveThreadTerminating 0x00F35B30.
// Shape: the outro arm ends in `break` (retail moves it out of line, 0x00D938AC, and jumps straight past the loop at 0x00D939F4), like the doorstep wait.
// Local names: seh_me / seh_Hero / mymap / speech_movie / PauseMyEntitiesPlease / ChatTimer / James as the landed script rows; house, door, inHouse, conversation,
//   jamesWasInHouse and saidComingTowards are descriptive.
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
// Map of the scene things (map<CCharString,CScriptGameResourceObjectScriptedThingBase>): _M_erase 0x00CD344A and operator[] 0x00CD3D2E are declared only, so the row calls the one body that Fable.exe has (size code; _M_erase calls ~pair 0x00CD27B4).
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_EMPTY_SCRIPT_ALIVE_CTOR_PASS31
#define FABLE_RETAIL_CQ_HOBBECAVESCRIPT_CGRANNY_MAIN
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CQ_HobbeCaveScript.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
class CScriptGameResourceObjectMovieBase;
#pragma auto_inline(off)
template<> CCountedPointer<CScriptGameResourceObjectMovieBase>::~CCountedPointer()
{
    if(Info){--Info->RefCount;if(Info->RefCount==0){Info->DeleteFunc(Info->Data);delete Info;}}
    Data=0;Info=0;
}
#pragma auto_inline(on)
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/CIsThingAlive.h"
#include "engine/CTimer.h"
#include "engine/fable_script_distance.h"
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
inline bool CScriptThing::IsAlive() const { return !PImp.IsNull() && PImp->IsAlive(); }
inline bool CScriptThing::MsgIsUsedBy(const CCharString& user) const { if (!PImp.Data) return false; return PImp->MsgIsUsedBy(user); }
inline CTimer::CTimer() : TimerIndex(pDSTGame->RegisterTimer()) { }
inline CTimer::~CTimer() { pDSTGame->DeregisterTimer(TimerIndex); }
FABLE_FORCEINLINE CTimer& CTimer::operator=(long time) { pDSTGame->SetTimer(TimerIndex, time); return *this; }
FABLE_FORCEINLINE long CTimer::GetTime() const { return pDSTGame->GetTimer(TimerIndex); }
#define GR_T if (IsActiveThreadTerminating()) return _Fail_Val.Return()
#define GR_START_SCRIPTING(thing, seh, priority) \
    if (seh.IsValid()) seh.Release(); \
    while (!Game->StartScriptingEntity(thing, seh, priority)) { \
        Game->NewScriptFrame(); \
        GR_T; \
    } \
    GR_T
#define GR_SPEAK(key) \
    if (Game->GetHealth(seh_me.GetScriptThing()) > 0.0f) { \
        seh_me.Speak(Game->GetHero(), key, GROUP_SELECT_NONE, false, true, false); \
        while (seh_me.IsPerformingScriptTask()) { \
            Game->NewScriptFrame(); \
            GR_T; \
        } \
        GR_T; \
    }

void NScript::CQ_HobbeCaveScript::CGranny::Main()
{
    TRetVoid _Fail_Val;
    SetPredicate(CIsThingAlive(Me));
    Game->NewScriptFrame();
    GR_T;
    CScriptGameResourceObjectScriptedThingBase seh_me;
    GR_START_SCRIPTING(Me, seh_me, SCRIPT_AI_PRIORITY_HIGHEST);
    CScriptThing house = Game->GetThingWithScriptName("GrannysHouse");
    CScriptThing door = Game->GetThingWithScriptName("GrannysHouseDoor");
    Game->SetThingPersistent(door, true);
    Game->MiniMapAddMarker(Me, "HUD_ORB_GREEN_SMALL");
    while (!ParentClass->BratReturned) {
        Game->NewScriptFrame();
        GR_T;
        if (door.IsAlive()) {
            GR_T;
            while (!door.MsgIsUsedBy("SCRIPT_NAME_HERO")) {
                Game->NewScriptFrame();
                GR_T;
                if (ParentClass->ReleaseBrat && Game->GetThingWithScriptName("James").IsAlive()) {
                    GR_T;
                    if (!WaitingOutside) {
                        GR_T;
                        Game->OpenDoor(door);
                        Game->EntityTeleportToThing(Me, Game->GetThingWithScriptName("HeroTalkPos"), false);
                        Game->EntitySetFacingAngleTowardsThing(Me, Game->GetHero(), false);
                        Game->MiniMapRemoveMarker(Me);
                        Game->SetThingHasInformation(Me, false, false, false);
                        WaitingOutside = true;
                    }
                    while (!Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
                        Game->NewScriptFrame();
                        GR_T;
                        if (!seh_me.IsPerformingScriptTask()) {
                            GR_T;
                            Game->EntitySetFacingAngleTowardsThing(Me, Game->GetHero(), false);
                        }
                    }
                    GR_T;
                    break;
                }
            }
        } else {
            GR_T;
            while (!Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
                Game->NewScriptFrame();
                GR_T;
            }
        }
        GR_T;
        GR_START_SCRIPTING(Me, seh_me, SCRIPT_AI_PRIORITY_HIGHEST);
        if (!IntroducedMyself && !ParentClass->ReleaseBrat) {
            GR_T;
            {
            CScriptGameResourceObjectScriptedThingBase seh_Hero;
            Game->StartScriptingEntity(Game->GetHero(), seh_Hero, SCRIPT_AI_PRIORITY_HIGHEST);
            CScriptGameResourceObjectMovieBase speech_movie;
            Game->StartMovieSequence("", speech_movie);
            CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
            std::map<CCharString,CScriptGameResourceObjectScriptedThingBase> mymap;
            mymap["Hero"] = seh_Hero;
            mymap["Granny"] = seh_me;
            Game->FixMovieSequenceCamera(true);
            if (!Game->IsObjectInThingsPossession("OBJECT_HEXAGON_DOOR_KEY", Game->GetHero()))
                RunCutsceneMacro("CS_HOBBE_CAVE_GRANNY_INTRO_HERONOKEY", mymap, 0, 0, false, true);
            else
                RunCutsceneMacro("CS_HOBBE_CAVE_GRANNY_INTRO", mymap, 0, 0, false, true);
            Game->FixMovieSequenceCamera(false);
            }
            Game->SetQuestCardObjective(Game->GetActiveQuestName(), "TEXT_QUEST_HOBBE_CAVE_OBJECTIVE_02", "HobbeCaveEntranceTunnel", "Greatwood");
            IntroducedMyself = true;
        } else {
            GR_T;
            CScriptGameResourceObjectMovieBase speech_movie;
            Game->StartMovieSequence("", speech_movie);
            CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
            if (Game->GetThingWithScriptName("James").IsAlive()) {
                GR_T;
                Game->EntityTeleportToThing(Game->GetHero(), Game->GetThingWithScriptName("HeroEndPos"), false);
                Game->EntitySetFacingAngleTowardsThing(Me, Game->GetHero(), false);
                GR_SPEAK("TEXT_QST_036_GRANNY_OUTRO_10")
                ParentClass->BratReturned = true;
                ParentClass->MissionSucceeded = true;
                break;
            } else {
                GR_T;
                Game->EntityTeleportToThing(Game->GetHero(), Game->GetThingWithScriptName("HeroTalkPos"), false);
                Game->EntitySetFacingAngleTowardsThing(Me, Game->GetHero(), false);
                if (TimesTalkedTo != 0) {
                    GR_SPEAK("TEXT_QST_036_GRANNY_TALK_REPEATS_10")
                } else {
                    Game->OpenDoor(door);
                    Game->Pause(0.3f);
                    GR_SPEAK("TEXT_QST_036_GRANNY_TALK_SECOND_TIME_10")
                }
                ++TimesTalkedTo;
                Game->CameraResetToViewBehindHero(0.1f);
                Game->CloseDoor(door);
                Game->Pause(0.4f);
            }
        }
    }
    GR_T;
    Game->ClearThingHasInformation(Me);
    Game->SetIsPushableByHero(Me, true);
    Game->SetIsThingForcePushable(Me, true);
    Game->EntitySetAsRespondToHit(Me, true);
    Game->EntitySetAsDamageable(Me, true);
    Game->EntitySetAsKillable(Me, true, true);
    Game->EntitySetAsToAddToComboMultiplierWhenHit(Me, true);
    Game->EntitySetAsAllowedToFollowHero(Me, true);
    Game->EntitySetAsMarryable(Me, true);
    GR_START_SCRIPTING(Me, seh_me, SCRIPT_AI_PRIORITY_HIGH);
    CScriptThing James = Game->GetThingWithScriptName("James");
    CScriptThing inHouse = Game->GetThingWithScriptName("M_InHouse");
    CTimer ChatTimer;
    ChatTimer = 0;
    bool jamesWasInHouse = false;
    bool saidComingTowards = false;
    Game->EntityForceToLookAtThing(Me, James);
    while (James.IsAlive()) {
        Game->NewScriptFrame();
        GR_T;
        if (ChatTimer.GetTime() == 0) {
            GR_T;
            if (IsDistanceBetweenThingsUnder(inHouse, James, 4.0f)) {
                GR_T;
                Game->EntitySetFacingAngleTowardsThing(Me, James, false);
                long conversation = Game->AddNewConversation(Me, false, false);
                Game->AddPersonToConversation(conversation, Game->GetHero());
                Game->AddPersonToConversation(conversation, James);
                Game->AddLineToConversation(conversation, "TEXT_QST_036_GRANNY_JAMES_IN_HOUSE_10", false, Me, James);
                Game->AddLineToConversation(conversation, "TEXT_QST_036_GRANNY_JAMES_IN_HOUSE_30", false, Me, James);
                Game->AddLineToConversation(conversation, "TEXT_QST_036_GRANNY_JAMES_IN_HOUSE_40", false, Me, James);
                Game->AddLineToConversation(conversation, "TEXT_QST_036_GRANNY_JAMES_IN_HOUSE_20", false, Me, James);
                while (Game->IsConversationActive(conversation)) {
                    Game->NewScriptFrame();
                    GR_T;
                }
                GR_T;
                jamesWasInHouse = true;
                ChatTimer = 1;
            } else {
                GR_T;
                if (jamesWasInHouse) {
                    GR_T;
                    Game->EntitySetFacingAngleTowardsThing(Me, James, false);
                    long conversation = Game->AddNewConversation(Me, false, false);
                    Game->AddPersonToConversation(conversation, Game->GetHero());
                    Game->AddPersonToConversation(conversation, James);
                    Game->AddLineToConversation(conversation, "TEXT_QST_036_GRANNY_JAMES_LEAVING", false, Me, James);
                    ChatTimer = 8;
                } else if (!saidComingTowards) {
                    GR_T;
                    Game->EntitySetFacingAngleTowardsThing(Me, James, false);
                    long conversation = Game->AddNewConversation(Me, false, false);
                    Game->AddPersonToConversation(conversation, Game->GetHero());
                    Game->AddPersonToConversation(conversation, James);
                    Game->AddLineToConversation(conversation, "TEXT_QST_036_GRANNY_JAMES_COMING_TOWARDS", false, Me, James);
                    ChatTimer = 4;
                    saidComingTowards = true;
                }
            }
        }
    }
    GR_T;
    Game->EntityResetForceToLookAt(Me);
    seh_me.Release();
    for (;;) {
        Game->NewScriptFrame();
        GR_T;
    }
}
