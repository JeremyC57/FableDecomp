// Leaf: ?CGameScriptInterface_SetPlayerUsingMeleeDummies@@YGXE@Z
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCAISCRATCHPAD_SCRIPT_FLAGS
#include "engine/ETCInterfaceType.h"
#include "engine/CTCAIScratchpad.h"   // CTCAIScratchpad script flags (Ego_d.pdb static members)
// PlayerUsingMeleeDummies: was extern unsigned char g_playerUsingMeleeDummies;
bool CTCAIScratchpad::PlayerUsingMeleeDummies;
void __stdcall CGameScriptInterface_SetPlayerUsingMeleeDummies(unsigned char enabled)
{
    *(unsigned char*)&CTCAIScratchpad::PlayerUsingMeleeDummies = enabled;
}