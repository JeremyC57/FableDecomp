// CWorld::EAChargeUpWillSpell(const CGameEvent* event) -- the charge-up-will-spell event action: unless the hero view or an information screen is up,
// a yes/no question / quest-completion screen is showing, subtitles are displaying or a cutscene runs, a living, non-blocking hero enters PLAYER_MODE_CHARGE_UP_WILL_SPELL
// Leaf: ?EAChargeUpWillSpell@CWorld@@QAEXPBVCGameEvent@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0062A050, 181 bytes, __fastcall, `ret 4`. Name: Ego_r.pdb / FableWin.pdb ?EAChargeUpWillSpell@CWorld@@QAEXPBVCGameEvent@@@Z.
// Same TU and form as the landed header-based CWorld event actions (EAPutAway 0x0062A760, EACloseHeroInformationScreen 0x0062B3F0).
// Callees: ?GetPlayer@CWorld@@IAEPAVCPlayer@@K@Z 0x0049D850 (with GetPlayerNumber's signed byte +4; a named CPlayer* local keeps retail's order: the call
//   before the next argument push), ?GetCurrentMode@CPlayer@@QBE?AW4EPlayerMode@@XZ 0x00633BE0, ?AddMode@CPlayer@@QAEXW4EPlayerMode@@_N@Z 0x006345C0,
//   ?GetPHeroInfoScreensManager@CPlayerGui@@QBEPAVCManager@NHeroInformationScreens@@XZ 0x00437CD0 then NHeroInformationScreens::CManager::IsOpen (+0x34,
//   inline; FableWin.pdb), CPlayerGui::GetSubtitleRenderer (inline, FableWin.pdb) and CSubtitleRenderer::IsDisplayingText (+0x18+0xE5 = +0xFD) /
//   IsInCutscene (+0x18+0xDE = +0xF6), both inline (FableWin.pdb), on CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass 0x013B8790;
//   ?GetPControlledCreature@CPlayer@@QBEPAVCThingPlayerCreature@@XZ 0x00487DC0, ??$IS_THING_ALIVE@PAVCThingPlayerCreature@@@@YI_NABQAVCThingPlayerCreature@@@Z 0x0043DBD0.
//   ?HasMode@CPlayer@@QBE_NW4EPlayerMode@@@Z 0x00634160 (PLAYER_MODE_VIEW_HERO 47), ?IsBlocking@CThingCreatureBase@@QBE_NXZ 0x00664D00.
// (Held before as "engine/CPlayerGui.h does not model +0xF6 / +0xFD": the shared headers now carry both accessors; no header change.)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CGAMEEVENT_DATAPACKAGE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_EVENTACTIONS
#define FABLE_RETAIL_CWORLD_EVENTDISPATCH
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CSUBTITLERENDERER
#define FABLE_RETAIL_CSUBTITLERENDERER_INCUTSCENE
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER_LAYOUT
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER_ISOPEN
#define FABLE_RETAIL_TARGET_INFO_PASS30
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/ThingAlive.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/EPlayerMode.h"
#include "engine/CGameEvent.h"
#include "engine/CPlayer.h"
#include "engine/CWorld.h"
#include "engine/CPlayerGui.h"
#include "engine/NHeroInformationScreens_CManager.h"

void CWorld::EAChargeUpWillSpell(const CGameEvent* event)
{
    CPlayer* player = GetPlayer(event->GetPlayerNumber());
    if (player->HasMode(PLAYER_MODE_VIEW_HERO))
        return;
    if (CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get().GetPHeroInfoScreensManager()->IsOpen())
        return;
    player = GetPlayer(event->GetPlayerNumber());
    if (player->GetCurrentMode() == PLAYER_MODE_YES_NO_QUESTION || player->GetCurrentMode() == PLAYER_MODE_QUEST_COMPLETION_UI)
        return;
    if (CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get().GetSubtitleRenderer().IsDisplayingText()
        || CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get().GetSubtitleRenderer().IsInCutscene())
        return;
    CThingPlayerCreature* hero = player->GetPControlledCreature();
    if (!IS_THING_ALIVE(hero) || hero->IsBlocking())
        return;
    if (player->GetCurrentMode() != PLAYER_MODE_CHARGE_UP_WILL_SPELL)
        player->AddMode(PLAYER_MODE_CHARGE_UP_WILL_SPELL, false);
}