#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CQ_HANGINGTREEGOODSCRIPT
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE   // retail calls vector<CScriptThing>::erase(first, last) 0x008AC9D0
enum EScriptAIPriority { SCRIPT_AI_PRIORITY_LOWEST, SCRIPT_AI_PRIORITY_LOW, SCRIPT_AI_PRIORITY_MEDIUM, SCRIPT_AI_PRIORITY_HIGH, SCRIPT_AI_PRIORITY_HIGHEST };
#include "engine/C3DVector.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CQ_HangingTreeGoodScript.h"
#include "engine/fable_script_distance.h"
#include "engine/TRetVoid.h"
inline CScriptThing::CScriptThing() { }
inline CScriptThing::~CScriptThing() { }
FABLE_FORCEINLINE CScriptThing& CScriptThing::operator=(const CScriptThing& other) { PImp = other.PImp; return *this; }
inline bool CScriptThing::IsAlive() const { return PImp.Data && PImp.Data->IsAlive(); }
inline CCharString CScriptThing::GetDataString() const { if (PImp.IsNull()) return NullString; return PImp->GetDataString(); }
long FABLE_FASTCALL GFCharStringToInt(const CCharString&);   // 0x0099E7F0
bool FABLE_FASTCALL AreAllThingsInVectorDead(const std::vector<CScriptThing,std::allocator<CScriptThing> >&);    // 0x00CBED00
bool FABLE_FASTCALL AreAllThingsInVectorAlive(const std::vector<CScriptThing,std::allocator<CScriptThing> >&);   // 0x00CBED48

void NScript::CQ_HangingTreeGoodScript::DoConversations()
{
    TRetVoid _Fail_Val;
    while (!PartySuccessfullySetUp) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    std::vector<CScriptThing> guards;
    Game->GetAllThingsWithScriptName("HTG_Guard", guards);
    CScriptThing prisoner = Game->GetThingWithScriptName("HTG_Prisoner");
    CScriptThing talkingPoint;
    talkingPoint = Game->GetNearestWithScriptName(guards[0], "HTG_TalkingPoint");
    while (!AreAllThingsInVectorDead(guards)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        if (!talkingPoint.IsAlive()) break;
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        while (!IsDistanceBetweenThingsUnder(prisoner, talkingPoint, 7.0f)) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        }
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        if (!AreAllThingsInVectorAlive(guards)) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            guards.clear();
            Game->GetAllThingsWithScriptName("HTG_Guard", guards);
        }
        if (guards.size() >= 2) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            switch (GFCharStringToInt(talkingPoint.GetDataString())) {
            case 1: {
                long conv = Game->AddNewConversation(guards[0], false, false);
                Game->AddPersonToConversation(conv, guards[1]);
                Game->AddPersonToConversation(conv, prisoner);
                Game->AddLineToConversation(conv, "TEXT_QST_030_BSJ_CONVERSATION_GUARD1_1", false, guards[0], guards[1]);
                Game->AddLineToConversation(conv, "TEXT_QST_030_BSJ_CONVERSATION_GUARD2_1", false, guards[1], guards[0]);
                if (HTG_State == 4) return _Fail_Val.Return();
                Game->AddLineToConversation(conv, "TEXT_QST_030_BSJ_CONVERSATION_GUARD1_2", false, guards[0], guards[1]);
                break;
            }
            case 2: {
                long conv = Game->AddNewConversation(guards[0], false, false);
                Game->AddPersonToConversation(conv, guards[1]);
                Game->AddPersonToConversation(conv, prisoner);
                Game->AddLineToConversation(conv, "TEXT_QST_030_DFO_CONVERSATION_GUARD1_1", false, guards[0], Game->GetHero());
                Game->AddLineToConversation(conv, "TEXT_QST_030_DFO_CONVERSATION_PRISONER_1", false, prisoner, guards[0]);
                if (HTG_State == 4) return _Fail_Val.Return();
                Game->AddLineToConversation(conv, "TEXT_QST_030_DFO_CONVERSATION_GUARD1_2", false, guards[0], guards[1]);
                break;
            }
            case 3: {
                long conv = Game->AddNewConversation(guards[0], false, false);
                Game->AddPersonToConversation(conv, guards[1]);
                Game->AddPersonToConversation(conv, prisoner);
                Game->AddLineToConversation(conv, "TEXT_QST_030_DFT_CONVERSATION_GUARD1_1", false, guards[0], guards[1]);
                Game->AddLineToConversation(conv, "TEXT_QST_030_DFT_CONVERSATION_GUARD2_1", false, guards[1], guards[0]);
                if (HTG_State == 4) return _Fail_Val.Return();
                Game->AddLineToConversation(conv, "TEXT_QST_030_DFT_CONVERSATION_GUARD1_2", false, guards[0], guards[1]);
                break;
            }
            case 4: {
                long conv = Game->AddNewConversation(guards[0], false, false);
                Game->AddPersonToConversation(conv, guards[1]);
                Game->AddPersonToConversation(conv, prisoner);
                Game->AddLineToConversation(conv, "TEXT_QST_030_GW_CONVERSATION_GUARD2_1", false, guards[1], guards[0]);
                Game->AddLineToConversation(conv, "TEXT_QST_030_GW_CONVERSATION_GUARD1_1", false, guards[0], guards[1]);
                if (HTG_State == 4) return _Fail_Val.Return();
                Game->AddLineToConversation(conv, "TEXT_QST_030_GW_CONVERSATION_GUARD2_2", false, guards[1], guards[0]);
                break;
            }
            }
        } else if (guards.size() >= 1) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            switch (GFCharStringToInt(talkingPoint.GetDataString())) {
            case 1: {
                long conv = Game->AddNewConversation(guards[0], false, false);
                Game->AddPersonToConversation(conv, prisoner);
                Game->AddLineToConversation(conv, "TEXT_QST_030_BSJ_CONVERSATION_GUARDSOLO_1", false, guards[0], prisoner);
                Game->AddLineToConversation(conv, "TEXT_QST_030_BSJ_CONVERSATION_PRISONERSOLO_1", false, prisoner, guards[0]);
                break;
            }
            case 2: {
                long conv = Game->AddNewConversation(guards[0], false, false);
                Game->AddPersonToConversation(conv, prisoner);
                Game->AddLineToConversation(conv, "TEXT_QST_030_DFO_CONVERSATION_GUARDSOLO_1", false, guards[0], Game->GetHero());
                Game->AddLineToConversation(conv, "TEXT_QST_030_DFO_CONVERSATION_PRISONERSOLO_1", false, prisoner, guards[0]);
                break;
            }
            case 3: {
                long conv = Game->AddNewConversation(guards[0], false, false);
                Game->AddPersonToConversation(conv, prisoner);
                Game->AddLineToConversation(conv, "TEXT_QST_030_DFT_CONVERSATION_GUARDSOLO_1", false, guards[0], Game->GetHero());
                Game->AddLineToConversation(conv, "TEXT_QST_030_DFT_CONVERSATION_PRISONERSOLO_1", false, prisoner, guards[0]);
                break;
            }
            case 4: {
                long conv = Game->AddNewConversation(guards[0], false, false);
                Game->AddPersonToConversation(conv, prisoner);
                Game->AddLineToConversation(conv, "TEXT_QST_030_GW_CONVERSATION_GUARDSOLO_1", false, guards[0], prisoner);
                Game->AddLineToConversation(conv, "TEXT_QST_030_GW_CONVERSATION_PRISONER_1", false, prisoner, guards[0]);
                break;
            }
            }
        }
        Game->RemoveThing(talkingPoint, false, true);
        talkingPoint = Game->GetNearestWithScriptName(guards[0], "HTG_TalkingPoint");
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
}
