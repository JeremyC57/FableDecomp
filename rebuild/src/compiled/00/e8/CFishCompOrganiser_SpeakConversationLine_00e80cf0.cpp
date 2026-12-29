// NScript::CV_FishingCompetitionScript::CFishCompOrganiser::SpeakConversationLine(CCharString line) -- open a new conversation with the organiser as its speaker, add the hero to it and let the organiser say the line to the hero
// Leaf: ?SpeakConversationLine@CFishCompOrganiser@CV_FishingCompetitionScript@NScript@@AAEXVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E80CF0, 100 bytes, `ret 4`.
// Identity: Ego_r.pdb and FableWin.pdb; called by CFishCompOrganiser::Main 0x00E801A0.
// Callees: CGameScriptInterfaceBase slots 364 AddNewConversation, 70 GetHero (twice), 365 AddPersonToConversation, 366 AddLineToConversation; ~CCharString 0x0099EAE0 (the line by value is
//   destroyed here).
// Classes: all from the shared headers (engine/NScript_CV_FishingCompetitionScript.h, as the row 0x00E801A0).
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CV_FISHINGCOMPETITIONSCRIPT_CFISHCOMPORGANISER_ALLOC_INCLASS
#define FABLE_RETAIL_FISH_ORGANISER_MAIN
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/NScript_CV_FishingCompetitionScript.h"

void NScript::CV_FishingCompetitionScript::CFishCompOrganiser::SpeakConversationLine(CCharString line)
{
    Conversation = Game->AddNewConversation(Me, false, false);
    Game->AddPersonToConversation(Conversation, Game->GetHero());
    Game->AddLineToConversation(Conversation, line, false, Me, Game->GetHero());
}
