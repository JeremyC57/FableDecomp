// NScript::CQ_GuildTrainingScript::CBirdKiller::Main() -- the guild's bird killer: take scripted control, unkillable, information over her head, friends with everything; on the first run spawn a guild sparrow ("KillBird") at every "BirdMarker", clear the quest's bird count and wait for the hero (mode 2): a help line when he is within 5.5 and the chat timer is spent; talked to, greet and ask (or re-ask) whether he will kill the birds, yes -> the gulls intro cut scene and mode 1, no -> refuse; in mode 1 comment on the birds handed in, pay GUI_GoldPerBird per bird the hero reports, bank them, and at 7 birds pay the GUI_BirdGoldBonus, clear the information marker and finish (mode 3: a closing chat line whenever the hero is near)
// Inline-budget: `#pragma auto_inline(off)` keeps CCountedPointer<CScriptGameResourceObjectMovieBase>::~CCountedPointer out of line (retail calls 0x006E7AB0 inside the otherwise expanded movie dtors at 0x00D4E864 / 0x00D4E8A7 / 0x00D4E930 / 0x00D4E9A2; the landed idiom of 0x00D524A0 / 0x00D76030 / 0x00E801A0; without it the build is 4389 bytes); `inline CScriptThing::~CScriptThing() { }` as the landed guild-training Mains.
// Leaf: ?Main@CBirdKiller@CQ_GuildTrainingScript@NScript@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D4DEA0, 4404 bytes (last `ret` + the return pads to 0x00D4EFD3, next start CWillApprentice::Main 0x00D4EFE0), private virtual thiscall (entity vtable 0x012CE310 slot 1), frame 0x90, no EH frame.
// Identity: Ego_r.pdb ?Main@CBirdKiller@CQ_GuildTrainingScript@NScript@@EAEXXZ; slot 1 of the entity vtable 0x012CE310 that the landed Alloc 0x00D42F40 stores (0 ??_G 0x00D43020, 2 Init 0x00D42FF0, 3 GetParentScript 0x00D42FE0, 5 OnPredicateFail 0x00D43010).
// Layout: Ego_r.pdb CBirdKiller (40 bytes): ParentClass +0x14 (pointer), PMasterData +0x18, BirdMode +0x1c, HaveChatted +0x20, CurrentBirds +0x24 (header opt-in
//   FABLE_RETAIL_CQ_GUILDTRAININGSCRIPT_BIRDKILLER); quest CurrentBirdsKilled +0x54; pGlobalScriptDef 0x0143E90C GUI_GoldPerBird +0xEFC / GUI_BirdGoldBonus +0xF00.
// Callees: interface slots 7 NewScriptFrame, 8 StartScriptingEntity, 39 MsgIsQuestionAnsweredYesOrNo, 70 GetHero, 75 GetAllThingsWithScriptName, 87-90 (pDSTGame timers),
//   91 CreateCreature, 114 GiveHeroYesNoQuestion, 126 GiveHeroGold, 264 GetHealth, 360 SetThingHasInformation, 361 ClearThingHasInformation, 364-366 conversations,
//   370 StartMovieSequence, 376 Pause, 379 PauseAllNonScriptedEntities, 477 SetThingPersistent, 517 EntitySetAsKillable (ghidra_out/cgsi_slots_aligned.tsv);
//   CScriptThing slots 6 GetPos, 27 MsgIsTalkedToBy, 67 SetFriendsWithEverythingFlag (virtual on Me / the marker); ~CScriptThing 0x004AA840; ~vector<CScriptThing> 0x008AC970;
//   STB IsValid 0x00CD23B9 / Release 0x00CD2770 / ~ 0x007E74D0 / operator= 0x008ABD10 / Speak 0x007E7390 / GetScriptThing 0x007E7490 / IsPerformingScriptTask 0x007E7450;
//   movie ctor 0x006E7B60 / dtor 0x006E7B80 / CCountedPointer dtor 0x006E7AB0; CTimer dtor 0x00CD4470; map ctor 0x00CDBF70 / operator[] 0x00CD3D2E / dtor 0x00CDBFB0;
//   RunCutsceneMacro 0x00CBFB7D; IsDistanceBetweenThingsUnder 0x00CBE2FF (hero first); IsActiveThreadTerminating 0x00F35B30; _ftol 0x00BFEA70.
// Local names: seh_me / seh_Hero / mymap / speech_movie / PauseMyEntitiesPlease / ChatTimer as the landed guild-training Mains; markers / bird / answer / conversation are descriptive.
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
// Map of the scene things (map<CCharString,CScriptGameResourceObjectScriptedThingBase>): _M_erase 0x00CD344A and operator[] 0x00CD3D2E are declared only, so the row calls the one body that Fable.exe has (size code; _M_erase calls ~pair 0x00CD27B4).
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_COPY
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_CQ_GUILDTRAININGSCRIPT_MAIN
#define FABLE_RETAIL_CQ_GUILDTRAININGSCRIPT_BIRDKILLER
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CQ_GuildTrainingScript.h"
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
#include "engine/CTimer.h"
#include "engine/CScriptDef.h"
#include "engine/CDefPointer.h"
#include "engine/fable_script_distance.h"
#include "stlport/fable_map.h"
enum EScriptAIPriority { SCRIPT_AI_PRIORITY_LOWEST=0, SCRIPT_AI_PRIORITY_LOW=1, SCRIPT_AI_PRIORITY_MEDIUM=2, SCRIPT_AI_PRIORITY_HIGH=3, SCRIPT_AI_PRIORITY_HIGHEST=4 };
enum ETextGroupSelectionMethod { GROUP_SELECT_NONE=0, GROUP_SELECT_RANDOM=1, GROUP_SELECT_RANDOM_NO_REPEAT=2, GROUP_SELECT_SEQUENTIAL=3, GROUP_SELECT_FIRST_ONLY=4 };
extern CGameScriptInterfaceBase* pDSTGame;   // 0x0143E8F8 ?pDSTGame@@3PAVCGameScriptInterfaceBase@@A
extern CDefPointer<const CScriptDef> pGlobalScriptDef;   // 0x0143E90C
void FABLE_FASTCALL RunCutsceneMacro(const CCharString&, std::map<CCharString,CScriptGameResourceObjectScriptedThingBase>&, std::map<CCharString,bool>*, std::map<CCharString,CCharString>*, bool, bool);   // 0x00CBFB7D
inline CScriptThing::~CScriptThing() { }
inline CTimer::CTimer() : TimerIndex(pDSTGame->RegisterTimer()) { }
inline CTimer::~CTimer() { pDSTGame->DeregisterTimer(TimerIndex); }
FABLE_FORCEINLINE CTimer& CTimer::operator=(long time) { pDSTGame->SetTimer(TimerIndex, time); return *this; }
FABLE_FORCEINLINE long CTimer::GetTime() const { return pDSTGame->GetTimer(TimerIndex); }
#define BK_T if (IsActiveThreadTerminating()) return
#define BK_START_SCRIPTING(thing, seh) \
    if (seh.IsValid()) seh.Release(); \
    while (!Game->StartScriptingEntity(thing, seh, SCRIPT_AI_PRIORITY_HIGHEST)) { \
        Game->NewScriptFrame(); \
        BK_T; \
    } \
    BK_T
#define BK_SPEAK(key) \
    if (Game->GetHealth(seh_me.GetScriptThing()) > 0.0f) { \
        seh_me.Speak(Game->GetHero(), key, GROUP_SELECT_NONE, false, true, false); \
        while (seh_me.IsPerformingScriptTask()) { \
            Game->NewScriptFrame(); \
            BK_T; \
        } \
        BK_T; \
    }
#define BK_SAY(text) { \
        long conversation = Game->AddNewConversation(Me, false, false); \
        Game->AddPersonToConversation(conversation, Game->GetHero()); \
        Game->AddLineToConversation(conversation, text, false, Me, Game->GetHero()); \
    }

void NScript::CQ_GuildTrainingScript::CBirdKiller::Main()
{
    CScriptGameResourceObjectScriptedThingBase seh_me;
    BK_START_SCRIPTING(Me, seh_me);
    Game->EntitySetAsKillable(Me, false, true);
    Game->SetThingHasInformation(Me, false, true, false);
    Me.SetFriendsWithEverythingFlag(true);
    if (BirdMode == 0) {
        BK_T;
        std::vector<CScriptThing> markers;
        Game->GetAllThingsWithScriptName("BirdMarker", markers);
        for (unsigned long i = 0; i < markers.size(); ++i) {
            BK_T;
            CScriptThing bird = Game->CreateCreature("CREATURE_BIRD_GUILD_SPARROW", markers[i].GetPos(), "KillBird", false);
            Game->SetThingPersistent(bird, true);
        }
        BK_T;
        ParentClass->CurrentBirdsKilled = 0;
        BirdMode = 2;
    }
    CTimer ChatTimer;
    ChatTimer = 15;
    while (BirdMode == 2) {
        Game->NewScriptFrame();
        BK_T;
        if (IsDistanceBetweenThingsUnder(Game->GetHero(), Me, 5.5f) && ChatTimer.GetTime() <= 0) {
            BK_T;
            BK_SAY("TEXT_QST_028_BIRD_KILLER_HELP")
            ChatTimer = 15;
        }
        if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
            BK_T;
            CScriptGameResourceObjectMovieBase speech_movie;
            Game->StartMovieSequence("", speech_movie);
            CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
            if (HaveChatted) {
                BK_T;
                Game->GiveHeroYesNoQuestion("TEXT_QST_028_BIRD_KILLER_REPEAT_QUESTION", "TEXT_OBJECT_HERO_ANSWER_YES", "TEXT_OBJECT_HERO_ANSWER_NO", "", true);
            } else {
                BK_T;
                HaveChatted = true;
                BK_SPEAK("TEXT_QST_028_BIRD_KILLER_GREET")
                Game->GiveHeroYesNoQuestion("TEXT_QST_028_BIRD_KILLER_QUESTION", "TEXT_OBJECT_HERO_ANSWER_YES", "TEXT_OBJECT_HERO_ANSWER_NO", "", true);
            }
            long answer = Game->MsgIsQuestionAnsweredYesOrNo();
            while (answer < 0) {
                Game->NewScriptFrame();
                BK_T;
                answer = Game->MsgIsQuestionAnsweredYesOrNo();
            }
            BK_T;
            if (answer == 1) {
                BK_T;
                BirdMode = 1;
                CScriptGameResourceObjectScriptedThingBase seh_Hero;
                BK_START_SCRIPTING(Game->GetHero(), seh_Hero);
                std::map<CCharString,CScriptGameResourceObjectScriptedThingBase> mymap;
                mymap["HERO"] = seh_Hero;
                mymap["ME"] = seh_me;
                RunCutsceneMacro("CS_GUILD_GULLS_INTRO", mymap, 0, 0, false, true);
            } else {
                BK_T;
                BK_SPEAK("TEXT_QST_028_BIRD_KILLER_REFUSE")
            }
        }
    }
    BK_T;
    while (BirdMode == 1) {
        Game->NewScriptFrame();
        BK_T;
        if (IsDistanceBetweenThingsUnder(Game->GetHero(), Me, 5.5f) && ChatTimer.GetTime() <= 0) {
            BK_T;
            if (CurrentBirds != 0) {
                BK_T;
                BK_SAY("TEXT_QST_028_BIRD_KILLER_ANY_MORE")
            } else {
                BK_T;
                BK_SAY("TEXT_QST_028_BIRD_KILLER_ANY")
            }
            ChatTimer = 15;
        }
        if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
            BK_T;
            if (ParentClass->CurrentBirdsKilled == 1) {
                BK_T;
                BK_SAY("TEXT_QST_028_BIRD_KILLER_ONE")
                Game->Pause(1.0f);
                Game->GiveHeroGold((long)pGlobalScriptDef->GUI_GoldPerBird);
            } else if (ParentClass->CurrentBirdsKilled != 0) {
                BK_T;
                BK_SAY("TEXT_QST_028_BIRD_KILLER_MORE")
                Game->Pause(1.0f);
                Game->GiveHeroGold((long)(ParentClass->CurrentBirdsKilled * pGlobalScriptDef->GUI_GoldPerBird));
            } else {
                BK_T;
                BK_SAY("TEXT_QST_028_BIRD_KILLER_NONE")
                Game->Pause(1.0f);
            }
            CurrentBirds += ParentClass->CurrentBirdsKilled;
            if (ParentClass->CurrentBirdsKilled != 0) {
                BK_T;
                ParentClass->CurrentBirdsKilled = 0;
                long conversation = Game->AddNewConversation(Me, false, false);
                if (CurrentBirds == 7) {
                    BK_T;
                    CScriptGameResourceObjectMovieBase speech_movie;
                    Game->StartMovieSequence("", speech_movie);
                    CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
                    BK_SPEAK("TEXT_QST_028_BIRD_KILLER_DONE")
                    Game->GiveHeroGold((long)pGlobalScriptDef->GUI_BirdGoldBonus);
                    BirdMode = 3;
                    Game->ClearThingHasInformation(Me);
                } else {
                    BK_T;
                    Game->AddPersonToConversation(conversation, Game->GetHero());
                    Game->AddLineToConversation(conversation, "TEXT_QST_028_BIRD_KILLER_NOT_DONE", false, Me, Game->GetHero());
                    Game->Pause(1.0f);
                }
            }
        }
    }
    BK_T;
    for (;; Game->NewScriptFrame()) {
        BK_T;
        if (IsDistanceBetweenThingsUnder(Game->GetHero(), Me, 5.5f) && ChatTimer.GetTime() <= 0) {
            BK_T;
            BK_SAY("TEXT_QST_028_BIRD_KILLER_FINISHED")
            ChatTimer = 15;
        }
    }
}
