// CWorld::EACloseHeroInformationScreen(const CGameEvent* event) -- unless the event's player is viewing the hero, and if the controlled
// creature is alive: removes every hero-information player mode, unpauses the world if the flag at 0x0137D76C was set and sets it, closes the
// hero-information screens, then lets the creature's trade component show its pending shop warning
// Leaf: ?EACloseHeroInformationScreen@CWorld@@QAEXPBVCGameEvent@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0062B3F0, 214 bytes, `ret 4`. Speed TU (the CWorld EA handlers).
// Name: Ego_r.pdb / FableWin.pdb ?EACloseHeroInformationScreen@CWorld@@QAEXPBVCGameEvent@@@Z (engine/CWorld.h EVENTACTIONS declares it).
// Callees: CWorld::GetPlayer 0x0049D850 (x3, `movsx` of the event's player byte: CGameEvent::GetPlayerNumber inline), CPlayer::HasMode
//   0x00634160 (PLAYER_MODE_VIEW_HERO 47), CPlayer::GetPControlledCreature 0x00487DC0 (x2), IS_THING_ALIVE (inline: the +0x91 dead bit),
//   CPlayerGui::Get (PClass 0x013B8790) -> GetPHeroInfoScreensManager 0x00437CD0 -> RemoveAllPlayerModes 0x0066E985 / Close 0x0066E73D,
//   CWorld::SetAsPaused 0x0049D8F0 (false), CThing::GetTC<CTCInventoryTrade> (TCI_INVENTORY_TRADE 23: the inline bitset test `test [eax+20h],
//   800000h` and LowerBound 0x0040F020), CTCInventoryTrade::ShowWarningIfNeeded 0x0059DABB (BEST AFTER runs/showwarning, which respells it;
//   declared by the add-only opt-in FABLE_RETAIL_CTCINVENTORYTRADE_SHOWWARNINGIFNEEDED).
// Global: 0x0137D76C byte, bound as ?GTeleportOpenedFromMap@@3_NA (rebuild/oracles/descriptive_names.tsv: a registered descriptive name,
//   table witness 0x0041E6D3); declared extern here as the landed 0x0041E6D3 / 0x005FBFA0 do.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_IS_THING_ALIVE_PASS30
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYTRADE
#define FABLE_RETAIL_CTCINVENTORYTRADE_SHOWWARNINGIFNEEDED
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CGAMEEVENT_DATAPACKAGE
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER_LAYOUT
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER_REGIONLOAD
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_EVENTACTIONS
#define FABLE_RETAIL_CWORLD_EVENTDISPATCH
#define FABLE_RETAIL_CWORLD_SETASPAUSED_DECL_ONLY
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CTCInventoryTrade.h"
#include "engine/EPlayerMode.h"
#include "engine/CGameEvent.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerGui.h"
#include "engine/NHeroInformationScreens_CManager.h"
#include "engine/CWorld.h"

extern bool GTeleportOpenedFromMap;                    // 0x0137D76C (descriptive_names.tsv)

void CWorld::EACloseHeroInformationScreen(const CGameEvent* event)
{
    CPlayer* player = GetPlayer(event->GetPlayerNumber());
    if (!player->HasMode(PLAYER_MODE_VIEW_HERO)) {
        if (IS_THING_ALIVE(GetPlayer(event->GetPlayerNumber())->GetPControlledCreature())) {
            CPlayerGui::Get().GetPHeroInfoScreensManager()->RemoveAllPlayerModes();
            if (GTeleportOpenedFromMap)
                SetAsPaused(false);
            GTeleportOpenedFromMap = true;
            CPlayerGui::Get().GetPHeroInfoScreensManager()->Close();
            CTCInventoryTrade* ptc_trade;
            if (GetPlayer(event->GetPlayerNumber())->GetPControlledCreature()->GetTC(TCI_INVENTORY_TRADE, &ptc_trade))
                ptc_trade->ShowWarningIfNeeded();
        }
    }
}