// NScript::CV_LostTraderScript::CLostTraderTrader::MakeRandomComment() -- say the next line, after the sixth a random one
// Leaf: ?MakeRandomComment@CLostTraderTrader@CV_LostTraderScript@NScript@@AAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EA4DE0. Name: FableWin.pdb and Ego_r.pdb.
// Layout: RandomComment +0x28.
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CV_LOSTTRADERSCRIPT_TRADER
extern "C" int __cdecl rand();                                   // 0x00BFEB16
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CV_LostTraderScript.h"
void NScript::CV_LostTraderScript::CLostTraderTrader::MakeRandomComment()
{
    unsigned long index = RandomComment++;
    if (index > 5) {
        if (IsActiveThreadTerminating())
            return;
        index = rand() % 5;
        RandomComment = 6;
    }
    long conversation = Game->AddNewConversation(Me, false, false);
    Game->AddPersonToConversation(conversation, Game->GetHero());
    switch (index) {
    case 0:
        Game->AddLineToConversation(conversation, "TEXT_QST_042_LOSTTRADER_QUICK", false, Me, Game->GetHero());
        break;
    case 1:
        Game->AddLineToConversation(conversation, "TEXT_QST_042_LOSTTRADER_FOLLOW", false, Me, Game->GetHero());
        break;
    case 2:
        Game->AddLineToConversation(conversation, "TEXT_QST_042_LOSTTRADER_SCARY", false, Me, Game->GetHero());
        break;
    case 3:
        Game->AddLineToConversation(conversation, "TEXT_QST_042_LOSTTRADER_STUPID", false, Me, Game->GetHero());
        break;
    case 4:
        Game->AddLineToConversation(conversation, "TEXT_QST_042_LOSTTRADER_BROTHER", false, Me, Game->GetHero());
        break;
    default:
        Game->AddLineToConversation(conversation, "TEXT_QST_042_LOSTTRADER_BANTER", false, Me, Game->GetHero());
        break;
    }
}
