// NScript::CV_FishingCompetitionScript::CFishCompOrganiser::Initialize() -- reset the conversation state, read the competition's rod / fish / prize counts from the script def and copy its rod and fish def names (stopping when the script is done), then set the organiser up (information marker, persistent, not pushable, no movement in actions) and attach it to the active quest
// Leaf: ?Initialize@CFishCompOrganiser@CV_FishingCompetitionScript@NScript@@AAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E81D10, 412 bytes, plain `ret`.
// Identity: Ego_r.pdb and FableWin.pdb; called by CFishCompOrganiser::Main 0x00E801A0.
// Callees: CCharString() 0x0099E4B0 / ~CCharString 0x0099EAE0 / operator= 0x0099EFB0, std::vector<CCharString>::resize(size_type, const CCharString&) 0x0043332C,
//   IsActiveThreadTerminating 0x00F35B30; game-interface slots 360 SetThingHasInformation, 477 SetThingPersistent, 844 SetIsPushableByHero (CScriptThing by value),
//   529 EntitySetAsUseMovementInActions, 655 GetActiveQuestName, 465 EntityAttachToScript.
// Classes: all from the shared headers (engine/NScript_CV_FishingCompetitionScript.h, as the row 0x00E801A0). The bodies of the CScriptThing copy, which retail expands
//   here, follow the includes.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY   // resize(n, x) 0x0043332C is size code and only called here
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CV_FISHINGCOMPETITIONSCRIPT_CFISHCOMPORGANISER_ALLOC_INCLASS
#define FABLE_RETAIL_FISH_ORGANISER_MAIN
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/NScript_CV_FishingCompetitionScript.h"
#include "engine/fable_script_def_global.h"          // pGlobalScriptDef 0x0143E90C
inline CScriptThing::CScriptThing(const CScriptThing& other) : CBaseClass(other), PImp(other.PImp) { }
inline CScriptThing& CScriptThing::operator=(const CScriptThing& other) { PImp = other.PImp; return *this; }

void NScript::CV_FishingCompetitionScript::CFishCompOrganiser::Initialize()
{
    Conversation = -1;
    CommentHitByHero = false;
    FishingPrizes = pGlobalScriptDef->FishingPrizes;
    FishTypesInGame = pGlobalScriptDef->FishTypesInGame;
    FishingRodsInGame = pGlobalScriptDef->FishingRodsInGame;
    RodDef.resize(FishingRodsInGame);
    FishDef.resize(FishTypesInGame);
    for (long i = 0; i < FishingRodsInGame; ++i) {
        if (IsActiveThreadTerminating())
            return;
        RodDef[i] = pGlobalScriptDef->FishRodDefNames[i];
    }
    if (IsActiveThreadTerminating())
        return;
    for (long j = 0; j < FishTypesInGame; ++j) {
        if (IsActiveThreadTerminating())
            return;
        FishDef[j] = pGlobalScriptDef->FishDefNames[j];
    }
    if (IsActiveThreadTerminating())
        return;
    Game->SetThingHasInformation(Me, false, true, false);
    Game->SetThingPersistent(Me, true);
    Game->SetIsPushableByHero(Me, false);
    Game->EntitySetAsUseMovementInActions(Me, false);
    Game->EntityAttachToScript(Me, Game->GetActiveQuestName());
}
