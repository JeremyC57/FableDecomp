// CFanMarker::Main controls the three arena fans, their conversations and the two hit scenes.
// Leaf: ?Main@CFanMarker@CQ_ArenaHoldingScriptScript@NScript@@EAEXXZ
// Flags: none
// Retail 00CF4EC0 through 00CF66D3 includes two switch tables.
#define FABLE_RETAIL_ARENA_FAN_MARKER_CONSTRUCTOR_PASS32
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR
#define FABLE_RETAIL_MURDER_GUARD_MOVIE_PIMP_DECL_P50
#define FABLE_RETAIL_PHASE1_ARCHER_PASS26
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CQ_ARENAHOLDINGSCRIPTSCRIPT_FANMARKER
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/C3DVector.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CIsThingAlive.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/CTimer.h"
#include "engine/EScriptAIPriority.h"
#include "engine/ETextGroupSelectionMethod.h"
#include "engine/TRetVoid.h"
#include "engine/CQ_ArenaHoldingScriptScript.h"

bool FABLE_FASTCALL IsDistanceBetweenThingsUnder(const CScriptThing&, const CScriptThing&, float);
extern CGameScriptInterfaceBase* pDSTGame;                              // 0x0143E8F8
inline CTimer::CTimer() : TimerIndex(pDSTGame->RegisterTimer()) {}
CTimer::~CTimer() { pDSTGame->DeregisterTimer(TimerIndex); }
inline CTimer& CTimer::operator=(long time) { pDSTGame->SetTimer(TimerIndex,time); return *this; }
inline long CTimer::GetTime() const { return pDSTGame->GetTimer(TimerIndex); }
inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& t):Thing(t) {}
inline NScript::CIsThingAlive::~CIsThingAlive() { }
inline CScriptThing::~CScriptThing() { }
inline NScript::CQ_ArenaHoldingScriptScript::CFanMarker::CFanMarker(
    CQ_ArenaHoldingScriptScript& parent, CScriptDataBase* data, const CScriptThing& me)
    : CEntityScriptBase(parent.Game, me), ParentClass(parent)
{
    PMasterData = (CQ_SunnyvaleMasterData*)data;
}

inline void NScript::CQ_ArenaHoldingScriptScript::CFanMarker::Main()
{
    TRetVoid _Fail_Val;
    SetPredicate(CIsThingAlive(Me));
    Game.NewScriptFrame();
    if (IsActiveThreadTerminating())
        return _Fail_Val.Return();
    CScriptThing OakValeFan = Game.GetThingWithScriptName("OakvaleFan");
    CScriptThing BowerstoneFan = Game.GetThingWithScriptName("BowerstoneFan");
    CScriptThing HookCoastFan = Game.GetThingWithScriptName("HookCoastFan");
    long ChatLevel = 0;
    Game.EntitySetAsKillable(OakValeFan, false, true);
    Game.EntitySetAsKillable(HookCoastFan, false, true);
    Game.EntitySetAsKillable(BowerstoneFan, false, true);
    CScriptGameResourceObjectScriptedThingBase seh_OakValeFan;
    CScriptGameResourceObjectScriptedThingBase seh_BowerstoneFan;
    CScriptGameResourceObjectScriptedThingBase seh_HookCoastFan;
    CTimer ChatTimer;
    ChatTimer = 0;
    while (!ParentClass.FansCanLeaveNow && !Game.IsQuestCompleted("Q_Arena")) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating())
            return _Fail_Val.Return();
        if (ParentClass.PlayerAttackedFans) {
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            Game.StartScriptingEntity(OakValeFan, seh_OakValeFan, SCRIPT_AI_PRIORITY_HIGHEST);
            Game.StartScriptingEntity(BowerstoneFan, seh_BowerstoneFan, SCRIPT_AI_PRIORITY_HIGHEST);
            Game.StartScriptingEntity(HookCoastFan, seh_HookCoastFan, SCRIPT_AI_PRIORITY_HIGHEST);
            if (!ParentClass.InHitCutsceneAlready) {
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
                ParentClass.InHitCutsceneAlready = true;
                CScriptGameResourceObjectMovieBase speech_movie;
                Game.StartMovieSequence("", speech_movie);
                CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                if (Game.GetHealth(seh_OakValeFan.GetScriptThing()) > 0.0f) {
                    seh_OakValeFan.Speak(Game.GetHero(), "TEXT_QST_005_V2_FAN_OAKVALE_CHAT_HIT", GROUP_SELECT_NONE, false, true, false);
                    while (!(!seh_OakValeFan.IsPerformingScriptTask())) {
                        Game.NewScriptFrame();
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                    }
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                }
                if (Game.GetHealth(seh_BowerstoneFan.GetScriptThing()) > 0.0f) {
                    seh_BowerstoneFan.Speak(Game.GetHero(), "TEXT_QST_005_V2_FAN_BOWERSTONE_CHAT_HIT", GROUP_SELECT_NONE, false, true, false);
                    while (!(!seh_BowerstoneFan.IsPerformingScriptTask())) {
                        Game.NewScriptFrame();
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                    }
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                }
                if (Game.GetHealth(seh_HookCoastFan.GetScriptThing()) > 0.0f) {
                    seh_HookCoastFan.Speak(Game.GetHero(), "TEXT_QST_005_V2_FAN_HOOK_COAST_CHAT_HIT", GROUP_SELECT_NONE, false, true, false);
                    while (!(!seh_HookCoastFan.IsPerformingScriptTask())) {
                        Game.NewScriptFrame();
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                    }
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                }
                ParentClass.InHitCutsceneAlready = false;
            } else {
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
                long HLStyleConversationIndex = Game.AddNewConversation(OakValeFan, false, false);
                Game.AddPersonToConversation(HLStyleConversationIndex, HookCoastFan);
                Game.AddPersonToConversation(HLStyleConversationIndex, BowerstoneFan);
                Game.AddPersonToConversation(HLStyleConversationIndex, Game.GetHero());
                Game.AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_005_V2_FAN_OAKVALE_CHAT_HIT", false, OakValeFan, Game.GetHero());
                Game.AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_005_V2_FAN_BOWERSTONE_CHAT_HIT", false, HookCoastFan, Game.GetHero());
                Game.AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_005_V2_FAN_HOOK_COAST_CHAT_HIT", false, BowerstoneFan, Game.GetHero());
            }
            ParentClass.FansCanLeaveNow = true;
            Game.EntitySetAsKillable(OakValeFan, true, true);
            Game.EntitySetAsKillable(HookCoastFan, true, true);
            Game.EntitySetAsKillable(BowerstoneFan, true, true);
            if (seh_OakValeFan.IsValid())
                seh_OakValeFan.Release();
            if (seh_HookCoastFan.IsValid())
                seh_HookCoastFan.Release();
            if (seh_BowerstoneFan.IsValid())
                seh_BowerstoneFan.Release();
        } else if (IsDistanceBetweenThingsUnder(Me, Game.GetHero(), 4.0f) && ChatTimer.GetTime() <= 0) {
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            long Conversation;
            switch (ChatLevel) {
            case 0:
            {
                Conversation = Game.AddNewConversation(BowerstoneFan, false, false);
                Game.AddPersonToConversation(Conversation, OakValeFan);
                Game.AddLineToConversation(Conversation, "TEXT_QST_005_V2_FAN_EARLY_CHAT_FIRST", false, BowerstoneFan, OakValeFan);
                ChatTimer = 3;
                ++ChatLevel;
                break;
            }
            case 1:
            {
                Conversation = Game.AddNewConversation(OakValeFan, false, false);
                Game.AddPersonToConversation(Conversation, BowerstoneFan);
                Game.AddLineToConversation(Conversation, "TEXT_QST_005_V2_FAN_EARLY_CHAT_SECOND", false, OakValeFan, BowerstoneFan);
                ChatTimer = 3;
                ++ChatLevel;
                break;
            }
            case 2:
            {
                Conversation = Game.AddNewConversation(HookCoastFan, false, false);
                Game.AddPersonToConversation(Conversation, OakValeFan);
                Game.AddLineToConversation(Conversation, "TEXT_QST_005_V2_FAN_EARLY_CHAT_THIRD", false, HookCoastFan, OakValeFan);
                ChatTimer = 3;
                ++ChatLevel;
                break;
            }
            case 3:
            {
                Conversation = Game.AddNewConversation(HookCoastFan, false, false);
                Game.AddPersonToConversation(Conversation, OakValeFan);
                Game.AddLineToConversation(Conversation, "TEXT_QST_005_V2_FAN_EARLY_CHAT_FOURTH", false, HookCoastFan, OakValeFan);
                ChatTimer = 3;
                ++ChatLevel;
                break;
            }
            case 4:
            {
                Conversation = Game.AddNewConversation(BowerstoneFan, false, false);
                Game.AddPersonToConversation(Conversation, HookCoastFan);
                Game.AddLineToConversation(Conversation, "TEXT_QST_005_V2_FAN_EARLY_CHAT_FIFTH", false, BowerstoneFan, HookCoastFan);
                ChatTimer = 3;
                ++ChatLevel;
                break;
            }
            case 5:
            {
                Conversation = Game.AddNewConversation(OakValeFan, false, false);
                Game.AddPersonToConversation(Conversation, HookCoastFan);
                Game.AddLineToConversation(Conversation, "TEXT_QST_005_V2_FAN_EARLY_CHAT_SIXTH", false, OakValeFan, HookCoastFan);
                ChatTimer = 3;
                ++ChatLevel;
                break;
            }
            case 6:
            {
                Conversation = Game.AddNewConversation(BowerstoneFan, false, false);
                Game.AddPersonToConversation(Conversation, OakValeFan);
                Game.AddLineToConversation(Conversation, "TEXT_QST_005_V2_FAN_EARLY_CHAT_SEVENTH", false, BowerstoneFan, OakValeFan);
                ++ChatLevel;
                ChatTimer = 3;
                break;
            }
            case 7:
            {
                Conversation = Game.AddNewConversation(OakValeFan, false, false);
                Game.AddPersonToConversation(Conversation, BowerstoneFan);
                Game.AddLineToConversation(Conversation, "TEXT_QST_005_V2_FAN_EARLY_CHAT_EIGTH", false, OakValeFan, BowerstoneFan);
                ++ChatLevel;
                ChatTimer = 3;
                break;
            }
            case 8:
            {
                Conversation = Game.AddNewConversation(BowerstoneFan, false, false);
                Game.AddPersonToConversation(Conversation, OakValeFan);
                Game.AddLineToConversation(Conversation, "TEXT_QST_005_V2_FAN_EARLY_CHAT_NINTH", false, BowerstoneFan, OakValeFan);
                ++ChatLevel;
                ChatTimer = 3;
                ParentClass.OakvaleInsult = true;
                break;
            }
            case 9:
            {
                Conversation = Game.AddNewConversation(OakValeFan, false, false);
                Game.AddPersonToConversation(Conversation, BowerstoneFan);
                Game.AddLineToConversation(Conversation, "TEXT_QST_005_V2_FAN_EARLY_CHAT_TENTH", false, OakValeFan, BowerstoneFan);
                ++ChatLevel;
                ChatTimer = 3;
                break;
            }
            case 10:
            {
                Conversation = Game.AddNewConversation(BowerstoneFan, false, false);
                Game.AddPersonToConversation(Conversation, OakValeFan);
                Game.AddLineToConversation(Conversation, "TEXT_QST_005_V2_FAN_EARLY_CHAT_ELEVENTH", false, BowerstoneFan, OakValeFan);
                ++ChatLevel;
                ChatTimer = 3;
                break;
            }
            case 11:
            {
                Conversation = Game.AddNewConversation(OakValeFan, false, false);
                Game.AddPersonToConversation(Conversation, BowerstoneFan);
                Game.AddLineToConversation(Conversation, "TEXT_QST_005_V2_FAN_EARLY_CHAT_TWELFTH", false, OakValeFan, BowerstoneFan);
                ++ChatLevel;
                ChatTimer = 3;
                break;
            }
            case 12:
            {
                Conversation = Game.AddNewConversation(BowerstoneFan, false, false);
                Game.AddPersonToConversation(Conversation, OakValeFan);
                Game.AddLineToConversation(Conversation, "TEXT_QST_005_V2_FAN_EARLY_CHAT_OAKVALE_INSULT", false, BowerstoneFan, OakValeFan);
                ++ChatLevel;
                ChatTimer = 3;
                break;
            }
            case 13:
            {
                Conversation = Game.AddNewConversation(OakValeFan, false, false);
                Game.AddPersonToConversation(Conversation, BowerstoneFan);
                Game.AddLineToConversation(Conversation, "TEXT_QST_005_V2_FAN_EARLY_CHAT_BOWERSTONE_INSULT", false, OakValeFan, BowerstoneFan);
                ChatTimer = 3;
                ChatLevel = 12;
                break;
            }
            }
        }
    }
    if (IsActiveThreadTerminating())
        return _Fail_Val.Return();
    ChatLevel = 0;
    while (!ParentClass.FansCanLeaveNow && !ParentClass.ArenaOver) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating())
            return _Fail_Val.Return();
        if (ParentClass.PlayerAttackedFans) {
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            Game.StartScriptingEntity(OakValeFan, seh_OakValeFan, SCRIPT_AI_PRIORITY_HIGHEST);
            Game.StartScriptingEntity(BowerstoneFan, seh_BowerstoneFan, SCRIPT_AI_PRIORITY_HIGHEST);
            Game.StartScriptingEntity(HookCoastFan, seh_HookCoastFan, SCRIPT_AI_PRIORITY_HIGHEST);
            CScriptGameResourceObjectMovieBase speech_movie;
            Game.StartMovieSequence("", speech_movie);
            CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
            if (Game.GetHealth(seh_OakValeFan.GetScriptThing()) > 0.0f) {
                seh_OakValeFan.Speak(Game.GetHero(), "TEXT_QST_005_V2_FAN_OAKVALE_CHAT_HIT", GROUP_SELECT_NONE, false, true, false);
                while (!(!seh_OakValeFan.IsPerformingScriptTask())) {
                    Game.NewScriptFrame();
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                }
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
            }
            if (Game.GetHealth(seh_BowerstoneFan.GetScriptThing()) > 0.0f) {
                seh_BowerstoneFan.Speak(Game.GetHero(), "TEXT_QST_005_V2_FAN_BOWERSTONE_CHAT_HIT", GROUP_SELECT_NONE, false, true, false);
                while (!(!seh_BowerstoneFan.IsPerformingScriptTask())) {
                    Game.NewScriptFrame();
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                }
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
            }
            if (Game.GetHealth(seh_HookCoastFan.GetScriptThing()) > 0.0f) {
                seh_HookCoastFan.Speak(Game.GetHero(), "TEXT_QST_005_V2_FAN_HOOK_COAST_CHAT_HIT", GROUP_SELECT_NONE, false, true, false);
                while (!(!seh_HookCoastFan.IsPerformingScriptTask())) {
                    Game.NewScriptFrame();
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                }
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
            }
            ParentClass.FansCanLeaveNow = true;
            Game.EntitySetAsKillable(OakValeFan, true, true);
            Game.EntitySetAsKillable(HookCoastFan, true, true);
            Game.EntitySetAsKillable(BowerstoneFan, true, true);
            if (seh_OakValeFan.IsValid())
                seh_OakValeFan.Release();
            if (seh_HookCoastFan.IsValid())
                seh_HookCoastFan.Release();
            if (seh_BowerstoneFan.IsValid())
                seh_BowerstoneFan.Release();
        } else if (IsDistanceBetweenThingsUnder(Me, Game.GetHero(), 4.0f) && ChatTimer.GetTime() <= 0) {
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            long Conversation;
            switch (ChatLevel) {
            case 0:
            {
                Conversation = Game.AddNewConversation(OakValeFan, false, false);
                Game.AddPersonToConversation(Conversation, BowerstoneFan);
                Game.AddLineToConversation(Conversation, "TEXT_QST_005_V2_FAN_LATE_CHAT_FIRST", false, OakValeFan, BowerstoneFan);
                ChatTimer = 3;
                ++ChatLevel;
                Game.AddItemToContainer(OakValeFan, "OBJECT_HERO_HELMET_CHAINMAIL");
                break;
            }
            case 1:
            {
                Conversation = Game.AddNewConversation(BowerstoneFan, false, false);
                Game.AddPersonToConversation(Conversation, HookCoastFan);
                Game.AddLineToConversation(Conversation, "TEXT_QST_005_V2_FAN_LATE_CHAT_SECOND", false, BowerstoneFan, HookCoastFan);
                ChatTimer = 3;
                ++ChatLevel;
                break;
            }
            case 2:
            {
                Conversation = Game.AddNewConversation(OakValeFan, false, false);
                Game.AddPersonToConversation(Conversation, BowerstoneFan);
                Game.AddLineToConversation(Conversation, "TEXT_QST_005_V2_FAN_LATE_CHAT_THIRD", false, OakValeFan, BowerstoneFan);
                ChatTimer = 3;
                ++ChatLevel;
                break;
            }
            case 3:
            {
                Conversation = Game.AddNewConversation(HookCoastFan, false, false);
                Game.AddPersonToConversation(Conversation, BowerstoneFan);
                Game.AddLineToConversation(Conversation, "TEXT_QST_005_V2_FAN_LATE_CHAT_FOURTH", false, HookCoastFan, BowerstoneFan);
                ChatTimer = 3;
                ++ChatLevel;
                break;
            }
            case 4:
            {
                Conversation = Game.AddNewConversation(OakValeFan, false, false);
                Game.AddPersonToConversation(Conversation, HookCoastFan);
                Game.AddLineToConversation(Conversation, "TEXT_QST_005_V2_FAN_LATE_CHAT_FIFTH", false, OakValeFan, HookCoastFan);
                ChatTimer = 3;
                ++ChatLevel;
                break;
            }
            case 5:
            {
                Conversation = Game.AddNewConversation(HookCoastFan, false, false);
                Game.AddPersonToConversation(Conversation, BowerstoneFan);
                Game.AddLineToConversation(Conversation, "TEXT_QST_005_V2_FAN_LATE_CHAT_SIXTH", false, HookCoastFan, BowerstoneFan);
                ChatTimer = 3;
                ++ChatLevel;
                break;
            }
            case 6:
            {
                Conversation = Game.AddNewConversation(BowerstoneFan, false, false);
                Game.AddPersonToConversation(Conversation, HookCoastFan);
                Game.AddLineToConversation(Conversation, "TEXT_QST_005_V2_FAN_LATE_CHAT_SEVENTH", false, BowerstoneFan, HookCoastFan);
                ChatTimer = 3;
                ++ChatLevel;
                ParentClass.ArenaOver = true;
                Game.EntitySetAsKillable(OakValeFan, true, true);
                Game.EntitySetAsKillable(HookCoastFan, true, true);
                Game.EntitySetAsKillable(BowerstoneFan, true, true);
                break;
            }
            }
        }
    }
    if (IsActiveThreadTerminating())
        return _Fail_Val.Return();
    for (;;) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating())
            return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating())
        return _Fail_Val.Return();

}

CCountedPointer<CEntityScriptBase> FABLE_FASTCALL NScript::CQ_ArenaHoldingScriptScript::CFanMarker::Alloc(
    CQ_ArenaHoldingScriptScript& parent, CScriptDataBase* data, const CScriptThing& me)
{
    return CCountedPointer<CEntityScriptBase>(new CFanMarker(parent, data, me));
}
