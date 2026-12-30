// CFH_Prisoner::MakeComment() -- the prophet of this cage says the prophet comment of the quest to the hero, then his flag is cleared
// Leaf: ?MakeComment@CFH_Prisoner@CQ_FireHeartScript@NScript@@AAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D3ACE0, 113 bytes.
// Name: Ego_r.pdb and FableWin.pdb. The statements are those of the debug build (FableWin 0x03702060).
// Caller: CFH_Prisoner::Main 0x00D3A4A0.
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

void NScript::CQ_FireHeartScript::CFH_Prisoner::MakeComment()
{
    long conversation = Game->AddNewConversation(Me, true, false);
    Game->AddPersonToConversation(conversation, Game->GetHero());
    Game->AddLineToConversation(conversation, ParentClass->ProphetComment, false, Me, Game->GetHero());
    ParentClass->ShouldProphetSpeak[MyCageNumber] = false;
}
