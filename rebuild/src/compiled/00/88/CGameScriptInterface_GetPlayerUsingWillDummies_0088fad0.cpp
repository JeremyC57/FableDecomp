// Leaf: ?CGameScriptInterface_GetPlayerUsingWillDummies@@YA_NPAX@Z
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCAISCRATCHPAD_SCRIPT_FLAGS
#include "engine/ETCInterfaceType.h"
#include "engine/CTCAIScratchpad.h"   // CTCAIScratchpad script flags (Ego_d.pdb static members)
// PlayerUsingWillDummies: was extern bool g_PlayerUsingWillDummies;

bool CGameScriptInterface_GetPlayerUsingWillDummies(void* self)
{
    return CTCAIScratchpad::PlayerUsingWillDummies;
}