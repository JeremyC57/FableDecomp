// Leaf: ?CGameScriptInterface_SetPlayerUsingRangedDummies@@YIXPAVCGameScriptInterface@@HE@Z
class CGameScriptInterface;
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCAISCRATCHPAD_SCRIPT_FLAGS
#include "engine/ETCInterfaceType.h"
#include "engine/CTCAIScratchpad.h"   // CTCAIScratchpad script flags (Ego_d.pdb static members)
// PlayerUsingRangedDummies: was extern unsigned char g_PlayerUsingRangedDummies;
void __fastcall CGameScriptInterface_SetPlayerUsingRangedDummies(CGameScriptInterface* self, int edx_dummy, unsigned char val)
{
    *(unsigned char*)&CTCAIScratchpad::PlayerUsingRangedDummies = val;
}