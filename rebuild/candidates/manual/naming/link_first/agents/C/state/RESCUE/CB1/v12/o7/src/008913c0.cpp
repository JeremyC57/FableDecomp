// CGameScriptInterface::IsHeroInTavernGame() const -- whether the main player has the tavern game mode (true as well with no player)
// Leaf: ?IsHeroInTavernGame@CGameScriptInterface@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008913C0, slot 737 of the class table 0x01260F0C (its one reference).
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_PLAYERMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETPLAYERMANAGER
#include "engine/CGameScriptInterface.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CPlayerManager.h"
#include "engine/EPlayerMode.h"
#include "engine/CPlayer.h"
#include "engine/CMainGameComponent.h"

bool CGameScriptInterface::IsHeroInTavernGame() const
{
    CPlayer* player = &CMainGameComponent::Get()->GetPlayerManager().GetMainPlayer();
    return !player || player->HasMode(PLAYER_MODE_TAVERN_GAME);
}
