// CWorld::EACloseInGameMenu(const CGameEvent* event) -- game-event action: unpause, take the event player out of the in-game menu mode, close the hero information screens
// Leaf: ?EACloseInGameMenu@CWorld@@QAEXPBVCGameEvent@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00629D60, 57 bytes, `ret 4`: SetAsPaused(false) 0x0049D8F0 out of line, GetPlayer 0x0049D850 on the event's
//   player, RemoveMode(0x17) 0x00634190, then CPlayerGui::Get() (the singleton word 0x013B8790) ->GetPHeroInfoScreensManager() 0x00437CD0 ->Close()
//   0x0066E73D.
// Identity: Ego_r.pdb + FableWin.pdb ?EACloseInGameMenu@CWorld@@QAEXPBVCGameEvent@@@Z; the landed CMainGameComponent::EventDispatch initialiser
//   0x0121B9B0 binds this spelling (reloc_bindings.tsv). The landed sibling EACloseLiveGUI 0x00629DA0 has the same body with PLAYER_MODE_LIVE_GUI.
// Callees (all bound in reloc_bindings.tsv): ?SetAsPaused@CWorld@@IAEX_N@Z, ?GetPlayer@CWorld@@IAEPAVCPlayer@@K@Z, ?RemoveMode@CPlayer@@QAEXW4EPlayerMode@@@Z,
//   ?GetPHeroInfoScreensManager@CPlayerGui@@QBEPAVCManager@NHeroInformationScreens@@XZ, ?Close@CManager@NHeroInformationScreens@@QAEXXZ; the singleton
//   ?PClass@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@0V?$CCountedPointer@VCPlayerGui@@@@A with its inline Get (engine/CTBaseSingletonNoDefaultAlloc.h).
//   0x17 = PLAYER_MODE_NAVIGATE_IN_GAME_MENU (engine/EPlayerMode.h).
// Model: engine/CWorld.h with the opt-in FABLE_RETAIL_CWORLD_SETASPAUSED_DECL_ONLY (the out-of-line call), engine/CPlayer.h, engine/CPlayerGui.h,
//   engine/NHeroInformationScreens_CManager.h.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_PLAYER_REMOVEMODE
#define FABLE_RETAIL_CGAMEEVENT_DATAPACKAGE
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER_LAYOUT
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER_REGIONLOAD
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_EVENTACTIONS
#define FABLE_RETAIL_CWORLD_EVENTDISPATCH
#define FABLE_RETAIL_CWORLD_SETASPAUSED_DECL_ONLY
#include "engine/EPlayerMode.h"
#include "engine/CGameEvent.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerGui.h"
#include "engine/NHeroInformationScreens_CManager.h"
#include "engine/CWorld.h"

void CWorld::EACloseInGameMenu(const CGameEvent* event)
{
    SetAsPaused(false);
    CPlayer* player = GetPlayer(event->GetPlayerNumber());
    player->RemoveMode(PLAYER_MODE_NAVIGATE_IN_GAME_MENU);
    CPlayerGui::Get().GetPHeroInfoScreensManager()->Close();
}