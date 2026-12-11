// Leaf: ?ConsoleSetControlScheme@NGlobalConsole@@YIXABV?$vector@VCGenericVar@@V?$allocator@VCGenericVar@@@std@@@std@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_PLAYERMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETPLAYERMANAGER
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_CGAMEPLAYERINTERFACE
#define FABLE_RETAIL_CGAMEPLAYERINTERFACE_SETCONTROLSCHEME
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CGENERICVAR_PASS27
#define FABLE_RETAIL_CGENERICVAR_GET_CHARSTRING
#define FABLE_RETAIL_GLOBAL_CONSOLE_COMMANDS_PASS32
#include "fable_string.h"
#include "engine/CGenericVar.h"
#include "engine/NGlobalConsole.h"
#include "engine/CMainGameComponent.h"
#include "engine/CPlayerManager.h"
#include "engine/CPlayer.h"
#include "engine/CGamePlayerInterface.h"
#include "engine/CGameDefinitionManager.h"

void FABLE_FASTCALL NGlobalConsole::ConsoleSetControlScheme(const std::vector<CGenericVar>& params)
{
    CCharString control_scheme;
    params[0].Get(control_scheme);
    const CGameDefinitionManager& def_manager = CGameDefinitionManager::Get();
    const long global_index = def_manager.GetDefGlobalIndexFromName(control_scheme);
    CMainGameComponent::Get()->GetPlayerManager().GetMainPlayer().GetPlayerInterface()->SetControlScheme(global_index);
}
