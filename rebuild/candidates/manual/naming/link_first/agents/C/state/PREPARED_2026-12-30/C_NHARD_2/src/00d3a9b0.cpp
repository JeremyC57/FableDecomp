// CFH_Prisoner::MakeRoundStartComment() -- the prophet of this cage says his line for the start of the round to the hero; after the first round the line depends on the mission history
// Leaf: ?MakeRoundStartComment@CFH_Prisoner@CQ_FireHeartScript@NScript@@AAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D3A9B0, 327 bytes.
// Name: Ego_r.pdb and FableWin.pdb. The statements are those of the debug build (FableWin 0x03701C90).
// The debug build asserts in the last else; Fable.exe keeps only the test of the thread there.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CQ_FIREHEARTSCRIPT_PRISONER
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CGameScriptInterface.h"
#include "engine/CQ_FireHeartScript.h"
#include "engine/fable_script_text.h"                  // GFIntToCharString 0x0099F830, operator+(const char*, const CCharString&) 0x0099F690

void NScript::CQ_FireHeartScript::CFH_Prisoner::MakeRoundStartComment()
{
    CCharString comment = "TEXT_QST_B01_PROPHET" + GFIntToCharString(MyCageNumber + 1) + "_START";
    if (ParentClass->PuzzleRound > 0) {
        if (IsActiveThreadTerminating())
            return;
        if (ParentClass->MissionHistory == 1) {
            if (IsActiveThreadTerminating())
                return;
            comment += "GOOD";
        } else if (ParentClass->MissionHistory == 2) {
            if (IsActiveThreadTerminating())
                return;
            comment += "DEFAULT";
        } else if (ParentClass->MissionHistory == 3) {
            if (IsActiveThreadTerminating())
                return;
            comment += "BAD";
        } else if (IsActiveThreadTerminating())
            return;
    }
    long conversation = Game->AddNewConversation(Me, true, false);
    Game->AddPersonToConversation(conversation, Game->GetHero());
    Game->AddLineToConversation(conversation, comment, false, Me, Game->GetHero());
}
