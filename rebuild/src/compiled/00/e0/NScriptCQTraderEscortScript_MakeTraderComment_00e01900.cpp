// Leaf: ?MakeTraderComment@CQ_TraderEscortScript@NScript@@QAE_NABVCCharString@@ABVCScriptThing@@W4ETraderComment@12@@Z
// Flags: /O2 /Oy /W3
// Inline-budget: the CScriptThing assignment expands in the fallback
// only. The scared-trader test calls GetDataString while the ordinary line expands it.
#define FABLE_RETAIL_CSCRIPTTHING_PROTECTED_NULLSTRING_PASS32
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_COPY
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
// Inline-budget: expand the literal comparisons directly. The ordinary
// text operator has a different out-of-line tail call at 00419EE0.
#define FABLE_RETAIL_SCRIPT_LITERAL_EQUALITY_PASS33
#define FABLE_RETAIL_BEARDY_ORIGINAL_TEXT_COMPARISON_PASS27
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_CBASICSTRING_TEXT_EQ_COMPARE_ZERO
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include <string.h>
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CTimer.h"
#include "engine/fable_script_def_global.h"
#include "engine/TRet.h"
#include "engine/NScript_CQ_TraderEscortScript.h"


extern CGameScriptInterfaceBase* pDSTGame;

FABLE_FORCEINLINE CScriptThing& CScriptThing::operator=(const CScriptThing& other)
{
    CBaseClass::operator=(other);
    PImp=other.PImp;
    return *this;
}

inline CCharString CScriptThing::GetDataString() const {
    if (PImp.IsNull()) return NullString;
    return PImp->GetDataString();
}

#include "engine/CScriptThingOperatorEq.h"           // the inline ??8 body (shared with its owner row 0x008AAE20)

FABLE_FORCEINLINE bool CScriptThing::operator!=(const CScriptThing& other) const {
    return !(*this == other);
}

FABLE_FORCEINLINE CTimer& CTimer::operator=(long time) {
    pDSTGame->SetTimer(TimerIndex, time);
    return *this;
}

inline bool CTimer::operator>(long limit) const {
    return pDSTGame->GetTimer(TimerIndex) > limit;
}

inline bool CScriptThing::IsDead() const {
    return !IsAlive();
}

bool NScript::CQ_TraderEscortScript::MakeTraderComment(
    const CCharString& comment_to_make, const CScriptThing& speaker, ETraderComment comment_type)
{
    TRet<bool> _Fail_Val(false);
    CScriptThing Trader = speaker;
    if (Trader.IsDead()) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        Trader = Game.GetNearestWithScriptName(Game.GetHero(), "DarkwoodTrader");
    }
    if (Trader.IsDead()) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        return false;
    }
    if (comment_type == TRADER_COMMENT_ATTACKED_SPEECH) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        CScriptThing TraderA = Game.GetNearestWithScriptName(Trader, "DarkwoodTrader");
        CScriptThing TraderB = Game.GetFurthestWithScriptName(Trader, "DarkwoodTrader");
        if (TraderA == TraderB) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
            TraderB = CScriptThing();
#ifdef _MSC_VER
#pragma inline_depth()
#endif
        }
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
        if (TraderA.GetDataString() != "SCARED") {
#ifdef _MSC_VER
#pragma inline_depth()
#endif
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            CScriptThing temp = TraderA;
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
            TraderA = TraderB;
            TraderB = temp;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
        }
        if (ScriptTextEquals(comment_to_make, "ROCK_TROLL_CLOSE")) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            Game.PlayCriteriaSoundOnThing(Game.GetThingWithScriptName("RockTrollTrigger"), "EARTH_TROLL_OFFSCREEN_ROAR");
            Game.Pause(1.0f);
        }
        long HLStyleConversationIndex = Game.AddNewConversation(speaker, false, false);
        Game.AddPersonToConversation(HLStyleConversationIndex, Game.GetHero());
        if (TraderA.IsAlive()) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            Game.AddPersonToConversation(HLStyleConversationIndex, TraderA);
            if (TraderB.IsAlive()) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                Game.AddPersonToConversation(HLStyleConversationIndex, TraderB);
                Game.AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_067_" + Trader.GetDataString() + "_" + comment_to_make, false, Trader, Game.GetHero());
                Game.AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_067_" + TraderA.GetDataString() + "_INTRO_RESPONSE_NO", false, TraderA, Game.GetHero());
                Game.AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_067_" + TraderB.GetDataString() + "_INTRO_RESPONSE_OATH", false, TraderB, Game.GetHero());
                Game.AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_067_" + TraderA.GetDataString() + "_INTRO_RESPONSE_BAD_NEWS", false, TraderA, Game.GetHero());
                Game.AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_067_" + Trader.GetDataString() + "_INTRO_RESPONSE_REWARD", false, Trader, Game.GetHero());
            } else {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                Game.AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_067_" + Trader.GetDataString() + "_" + comment_to_make, false, Trader, Game.GetHero());
                Game.AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_067_" + TraderA.GetDataString() + "_INTRO_RESPONSE_NO", false, TraderA, Game.GetHero());
                Game.AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_067_" + Trader.GetDataString() + "_INTRO_RESPONSE_REWARD", false, Trader, Game.GetHero());
            }
        }
        CommentTimer = pGlobalScriptDef->TE_TraderCommentDelay;
        return true;
    }
    if (CommentTimer > 0) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        return false;
    }
    long HLStyleConversationIndex = Game.AddNewConversation(Trader, false, false);
    Game.AddPersonToConversation(HLStyleConversationIndex, Game.GetHero());
    Game.AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_067_" + Trader.GetDataString() + "_" + comment_to_make, false, Trader, Game.GetHero());
    if (comment_type == TRADER_COMMENT_MULTIPLE) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        CScriptThing near_trader = Game.GetNearestWithScriptName(Trader, "DarkwoodTrader");
        if (near_trader.IsAlive() && near_trader != Trader && Game.TextEntryExists("TEXT_QST_067_" + near_trader.GetDataString() + "_" + comment_to_make + "_RESPONSE")) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            Game.AddPersonToConversation(HLStyleConversationIndex, near_trader);
            Game.AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_067_" + near_trader.GetDataString() + "_" + comment_to_make + "_RESPONSE", false, near_trader, Game.GetHero());
        }
    }
    CommentTimer = pGlobalScriptDef->TE_TraderCommentDelay;
    return true;
}
