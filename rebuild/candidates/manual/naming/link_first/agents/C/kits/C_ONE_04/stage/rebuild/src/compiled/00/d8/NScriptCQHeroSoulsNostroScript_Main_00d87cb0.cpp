// CQ_HeroSoulsNostroScript::Main() -- Hero Souls (Nostro): bind the five entity scripts, wait for GraveyardCircle, play the start cut-scene, give the quest card and start screen, set the objective, spawn the creature-generation and hit-watch threads, wait for Nostro's defeat, then play the success cut-scene, log the story entry and complete the quest
// Leaf: ?Main@CQ_HeroSoulsNostroScript@NScript@@UAEXXZ
// Naming wave 29 (family sfbh): engine/CSpawnedFuncBase.h now carries retail's implicit destructor and the real CCharString /
//   CCountedPointer<const NScript::CPredicateBase> members; header contract met here: engine/CCountedPointer.h included before it.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D87CB0, 1440 bytes (int3 padded).
// Callees: CCharString 0x0099EBF0 / 0x0099EC30 / ~ 0x0099EAE0, operator new 0x00BFEA1A, AddEntityScriptBinding 0x00CB8230
//   (binding vtable 0x012D4E68), PostAddScriptedEntities 0x00CB8930, IsActiveThreadTerminating 0x00CB7940,
//   CSpawnedFuncBase 0x00CDD450 (spawn vtable 0x012D4D40), AddSpawnedFunction 0x00CB7E50, PlayCutScene 0x00D89AD0 (by-value
//   name; manifest label "Main_InitializeFourierAnalysis_2" is junk), AddLogbookStoryEntryString 0x00CBE960 (__fastcall);
//   allocators 0x00D88420 / 0x00D885E0 / 0x00D88EC0 / 0x00D892A0 / 0x00D890A0; threads DealWithCreatureGeneration
//   0x00D89710, WatchForNostroHit 0x00D88260; CGameScriptInterface slots 7, 12, 64, 288, 295, 296, 309, 374, 376, 655.
// Layout: CScriptBase 0x40, Game +0x40, MasterScriptData +0x44 (its CollectedSoulFromNostro +0x68), KickedOffQuestStartScreen +0x4D.
// Shape: binding model and WAIT_UNTIL loops of the landed CV_ChickenKickingScript::Main 0x00E62A00.
// NScript (sweep 3): the script classes live in namespace NScript (Ego_r/FableWin name sets, e.g.
//   ?IsHeroDressedAsLady@CV_BordelloScript@NScript@@QAE_NXZ; every CV_/CQ_ script class is spelled ...@NScript@@ and
//   class-keyed); this row's class is now declared there (wrapped, struct->class). Same bytes.
// Headers and entity classes as the landed CQ_HeroSoulsGuildmasterScript::Main 0x00D84D60.
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_PREDICATE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CQ_HEROSOULSNOSTROSCRIPT_ENTITIES_ONE
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CQ_HeroSoulsNostroScript.h"
#include "engine/CEntityScriptBinding.h"
#include "engine/CSpawnedFuncBase.h"
#include "engine/CSpawnedFunc.h"
void __fastcall AddLogbookStoryEntryString(const CCharString& text);   // 0x00CBE960

namespace NScript {
#define FABLE_HSN_ENTITY(Name) \
    class CQ_HeroSoulsNostroScript::Name : public CEntityScriptBase { \
    public: \
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_HeroSoulsNostroScript&, CScriptDataBase*, const CScriptThing&); \
    };
FABLE_HSN_ENTITY(CSummonerToKill)            // Alloc 0x00D88420
FABLE_HSN_ENTITY(CGuardNearGraveyardPath)    // Alloc 0x00D885E0
FABLE_HSN_ENTITY(CUndeadSoldier)             // Alloc 0x00D88EC0
FABLE_HSN_ENTITY(CNostro)                    // Alloc 0x00D892A0
FABLE_HSN_ENTITY(CSUMMONED_CREATURE)         // Alloc 0x00D890A0
#undef FABLE_HSN_ENTITY
}

void NScript::CQ_HeroSoulsNostroScript::Main()
{
    AddEntityScriptBinding(new CEntityScriptBinding<CQ_HeroSoulsNostroScript>("SummonerToKill", this, &CSummonerToKill::Alloc, 0));
    AddEntityScriptBinding(new CEntityScriptBinding<CQ_HeroSoulsNostroScript>("GuardNearGraveyardPath", this, &CGuardNearGraveyardPath::Alloc, 1));
    AddEntityScriptBinding(new CEntityScriptBinding<CQ_HeroSoulsNostroScript>("UndeadSoldier", this, &CUndeadSoldier::Alloc, 0));
    AddEntityScriptBinding(new CEntityScriptBinding<CQ_HeroSoulsNostroScript>("Nostro", this, &CNostro::Alloc, 0));
    AddEntityScriptBinding(new CEntityScriptBinding<CQ_HeroSoulsNostroScript>("SUMMONED_CREATURE", this, &CSUMMONED_CREATURE::Alloc, 0));
    PostAddScriptedEntities();
    Game->PostAddScriptedEntities();
    while (!Game->IsRegionLoaded("GraveyardCircle")) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    PlayCutscene("CS_HEROSOULS_SOUL3_NOSTRO_START");
    Game->GiveHeroQuestCardDirectly("OBJECT_QUEST_CARD_HERO_SOULS_NOSTRO", Game->GetActiveQuestName(), true);
    Game->KickOffQuestStartScreen(Game->GetActiveQuestName(), true, false);
    KickedOffQuestStartScreen = true;
    Game->SetQuestCardObjective("Q_HeroSouls", "TEXT_QUEST_HERO_SOULS_OBJECTIVE_13", "GraveyardCircle", "Graveyard");
    AddSpawnedFunction(new CSpawnedFunc<CQ_HeroSoulsNostroScript>("DealWithCreatureGeneration", 0, this, &NScript::CQ_HeroSoulsNostroScript::DealWithCreatureGeneration), CCharString(""));
    AddSpawnedFunction(new CSpawnedFunc<CQ_HeroSoulsNostroScript>("WatchForNostroHit", 0, this, &NScript::CQ_HeroSoulsNostroScript::WatchForNostroHit), CCharString(""));
    Game->FadeScreenIn();
    while (!MasterScriptData->CollectedSoulFromNostro) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    Game->Pause(1.0f);
    PlayCutscene("CS_HEROSOULS_SOUL3_NOSTRO_SUCCESS");
    AddLogbookStoryEntryString("TEXT_QST_LOG_STORY_PLATINUM_370");
    Game->SetQuestAsCompleted(Game->GetActiveQuestName(), true, true, true);
    Game->FadeScreenIn();
}