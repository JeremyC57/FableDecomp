// Leaf: ?DoConversations@CQ_HangingTreeGoodScript@NScript@@QAEXXZ
// Inline-budget: retail expands scripted-handle assignments at both nearest-marker sites. The shared Kraken assignment opt-in supplies its existing expansion.
// Inferred: FableWin +33f..+3b1 returns on a dead talking point; the generated script checks termination before leaving that arm.
// Flags: /O2 /Oy /W3
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CQ_HANGINGTREEGOODSCRIPT
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE   // retail calls vector<CScriptThing>::erase(first, last) 0x008AC9D0
#define FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#include "engine/EScriptAIPriority.h"
#include "engine/TRetVoid.h"
#include "engine/C3DVector.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_CSCRIPTTHING_PROTECTED_NULLSTRING_PASS32
#define FABLE_RETAIL_KRAKEN_THING_MEMBERS_PASS31
#define FABLE_RETAIL_AMBUSH_TRADERS_SPY_INLINES_PASS30
#include "engine/CScriptThing.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CQ_HangingTreeGoodScript.h"
#include "engine/fable_script_distance.h"
inline CCharString CScriptThing::GetDataString() const { if (PImp.IsNull()) return NullString; return PImp->GetDataString(); }
long FABLE_FASTCALL GFCharStringToInt(const CCharString&);   // 0x0099E7F0
bool FABLE_FASTCALL AreAllThingsInVectorDead(const std::vector<CScriptThing,std::allocator<CScriptThing> >&);    // 0x00CBED00
bool FABLE_FASTCALL AreAllThingsInVectorAlive(const std::vector<CScriptThing,std::allocator<CScriptThing> >&);   // 0x00CBED48

void NScript::CQ_HangingTreeGoodScript::DoConversations()
{
    TRetVoid _Fail_Val;
    while (!PartySuccessfullySetUp) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
    }
    if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
    std::vector<CScriptThing> TalkingGuardVec;
    Game->GetAllThingsWithScriptName("HTG_Guard", TalkingGuardVec);
    CScriptThing Prisoner = Game->GetThingWithScriptName("HTG_Prisoner");
    CScriptThing NearestTalkingPoint;
    NearestTalkingPoint = Game->GetNearestWithScriptName(TalkingGuardVec[0], "HTG_TalkingPoint");
    while (!AreAllThingsInVectorDead(TalkingGuardVec)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
        if (NearestTalkingPoint.IsAlive()) {
            if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
            while (!IsDistanceBetweenThingsUnder(Prisoner, NearestTalkingPoint, 7.0f)) {
                Game->NewScriptFrame();
                if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
            }
            if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
        } else {
            if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
            return;
        }
        if (!AreAllThingsInVectorAlive(TalkingGuardVec)) {
            if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
            TalkingGuardVec.clear();
            Game->GetAllThingsWithScriptName("HTG_Guard", TalkingGuardVec);
        }
        if (TalkingGuardVec.size() >= 2) {
            if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
            switch (GFCharStringToInt(NearestTalkingPoint.GetDataString())) {
            case 1: {
                long HLStyleConversationIndex = Game->AddNewConversation(TalkingGuardVec[0], false, false);
                Game->AddPersonToConversation(HLStyleConversationIndex, TalkingGuardVec[1]);
                Game->AddPersonToConversation(HLStyleConversationIndex, Prisoner);
                Game->AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_030_BSJ_CONVERSATION_GUARD1_1", false, TalkingGuardVec[0], TalkingGuardVec[1]);
                Game->AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_030_BSJ_CONVERSATION_GUARD2_1", false, TalkingGuardVec[1], TalkingGuardVec[0]);
                if (HTG_State == 4) return;
                Game->AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_030_BSJ_CONVERSATION_GUARD1_2", false, TalkingGuardVec[0], TalkingGuardVec[1]);
                break;
            }
            case 2: {
                long HLStyleConversationIndex = Game->AddNewConversation(TalkingGuardVec[0], false, false);
                Game->AddPersonToConversation(HLStyleConversationIndex, TalkingGuardVec[1]);
                Game->AddPersonToConversation(HLStyleConversationIndex, Prisoner);
                Game->AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_030_DFO_CONVERSATION_GUARD1_1", false, TalkingGuardVec[0], Game->GetHero());
                Game->AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_030_DFO_CONVERSATION_PRISONER_1", false, Prisoner, TalkingGuardVec[0]);
                if (HTG_State == 4) return;
                Game->AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_030_DFO_CONVERSATION_GUARD1_2", false, TalkingGuardVec[0], TalkingGuardVec[1]);
                break;
            }
            case 3: {
                long HLStyleConversationIndex = Game->AddNewConversation(TalkingGuardVec[0], false, false);
                Game->AddPersonToConversation(HLStyleConversationIndex, TalkingGuardVec[1]);
                Game->AddPersonToConversation(HLStyleConversationIndex, Prisoner);
                Game->AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_030_DFT_CONVERSATION_GUARD1_1", false, TalkingGuardVec[0], TalkingGuardVec[1]);
                Game->AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_030_DFT_CONVERSATION_GUARD2_1", false, TalkingGuardVec[1], TalkingGuardVec[0]);
                if (HTG_State == 4) return;
                Game->AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_030_DFT_CONVERSATION_GUARD1_2", false, TalkingGuardVec[0], TalkingGuardVec[1]);
                break;
            }
            case 4: {
                long HLStyleConversationIndex = Game->AddNewConversation(TalkingGuardVec[0], false, false);
                Game->AddPersonToConversation(HLStyleConversationIndex, TalkingGuardVec[1]);
                Game->AddPersonToConversation(HLStyleConversationIndex, Prisoner);
                Game->AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_030_GW_CONVERSATION_GUARD2_1", false, TalkingGuardVec[1], TalkingGuardVec[0]);
                Game->AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_030_GW_CONVERSATION_GUARD1_1", false, TalkingGuardVec[0], TalkingGuardVec[1]);
                if (HTG_State == 4) return;
                Game->AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_030_GW_CONVERSATION_GUARD2_2", false, TalkingGuardVec[1], TalkingGuardVec[0]);
                break;
            }
            }
        } else if (TalkingGuardVec.size() >= 1) {
            if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
            switch (GFCharStringToInt(NearestTalkingPoint.GetDataString())) {
            case 1: {
                long HLStyleConversationIndex = Game->AddNewConversation(TalkingGuardVec[0], false, false);
                Game->AddPersonToConversation(HLStyleConversationIndex, Prisoner);
                Game->AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_030_BSJ_CONVERSATION_GUARDSOLO_1", false, TalkingGuardVec[0], Prisoner);
                Game->AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_030_BSJ_CONVERSATION_PRISONERSOLO_1", false, Prisoner, TalkingGuardVec[0]);
                break;
            }
            case 2: {
                long HLStyleConversationIndex = Game->AddNewConversation(TalkingGuardVec[0], false, false);
                Game->AddPersonToConversation(HLStyleConversationIndex, Prisoner);
                Game->AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_030_DFO_CONVERSATION_GUARDSOLO_1", false, TalkingGuardVec[0], Game->GetHero());
                Game->AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_030_DFO_CONVERSATION_PRISONERSOLO_1", false, Prisoner, TalkingGuardVec[0]);
                break;
            }
            case 3: {
                long HLStyleConversationIndex = Game->AddNewConversation(TalkingGuardVec[0], false, false);
                Game->AddPersonToConversation(HLStyleConversationIndex, Prisoner);
                Game->AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_030_DFT_CONVERSATION_GUARDSOLO_1", false, TalkingGuardVec[0], Game->GetHero());
                Game->AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_030_DFT_CONVERSATION_PRISONERSOLO_1", false, Prisoner, TalkingGuardVec[0]);
                break;
            }
            case 4: {
                long HLStyleConversationIndex = Game->AddNewConversation(TalkingGuardVec[0], false, false);
                Game->AddPersonToConversation(HLStyleConversationIndex, Prisoner);
                Game->AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_030_GW_CONVERSATION_GUARDSOLO_1", false, TalkingGuardVec[0], Prisoner);
                Game->AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_030_GW_CONVERSATION_PRISONER_1", false, Prisoner, TalkingGuardVec[0]);
                break;
            }
            }
        }
        Game->RemoveThing(NearestTalkingPoint, false, true);
        NearestTalkingPoint = Game->GetNearestWithScriptName(TalkingGuardVec[0], "HTG_TalkingPoint");
    }
    if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
}
