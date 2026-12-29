// NScript::CV_FishingCompetitionScript::CFishCompOrganiser::AbortActiveConversation() -- when a conversation is running (Conversation != -1), remove it
// Leaf: ?AbortActiveConversation@CFishCompOrganiser@CV_FishingCompetitionScript@NScript@@AAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E80CD0, 23 bytes, plain `ret`.
// Identity: FableWin.pdb and Ego_d.pdb; called by CFishCompOrganiser::Main 0x00E801A0. Class and slot: Game +0x04, Conversation +0x4C, CGameScriptInterfaceBase slot 367 RemoveConversation(long, bool).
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

void NScript::CV_FishingCompetitionScript::CFishCompOrganiser::AbortActiveConversation()
{
    if (Conversation != -1)
        Game->RemoveConversation(Conversation, false);
}
