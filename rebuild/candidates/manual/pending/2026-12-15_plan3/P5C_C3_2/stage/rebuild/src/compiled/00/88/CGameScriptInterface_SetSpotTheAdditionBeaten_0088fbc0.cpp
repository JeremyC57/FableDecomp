// Leaf: ?CGameScriptInterface_SetSpotTheAdditionBeaten@@YIXPAVCGameScriptInterface@@HE@Z
#include "engine/CGameScriptInterface.h"  // retyped onto the PDB layout; byte parity re-verified
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCAISCRATCHPAD_SCRIPT_FLAGS
#include "engine/ETCInterfaceType.h"
#include "engine/CTCAIScratchpad.h"   // CTCAIScratchpad script flags (Ego_d.pdb static members)
// SpotTheAdditionBeaten: was extern unsigned char g_spotTheAdditionBeaten;
bool CTCAIScratchpad::SpotTheAdditionBeaten;
void __fastcall CGameScriptInterface_SetSpotTheAdditionBeaten(CGameScriptInterface* self, int edx, unsigned char val)
{
    (void)self; (void)edx;
    *(unsigned char*)&CTCAIScratchpad::SpotTheAdditionBeaten = val;
}