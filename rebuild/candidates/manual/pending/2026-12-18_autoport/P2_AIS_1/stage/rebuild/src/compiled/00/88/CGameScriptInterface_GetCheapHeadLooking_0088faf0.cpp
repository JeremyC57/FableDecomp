// Leaf: ?GetCheapHeadLooking@CGameScriptInterface@@UAE_NXZ
// Switch route (NF318, 2026-11-23): defined on the real class of engine/CGameScriptInterface.h under its class-model switch FABLE_RETAIL_NSCRIPT (was the flattened
//   free stand-in ?CGameScriptInterface_GetCheapHeadLooking@@YI_NPBUCGameScriptInterface@@@Z); the retail RTTI vftable placement (ghidra_out/labels_rtti_port.tsv) names this PDB member here.
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"   // switch route: the real class model
// Naming (kit P2_AIS_1, 2026-12-18): 0x013BAE1B binds ?CheapHeadLooking@CTCAIScratchpad@@2_NA (was the descriptive g_CheapHeadLooking): the Ego_d.pdb data symbol (one PDB name set, owner 2026-11-30; the CGameScriptInterface Set/Get accessors 0x0088FA80..0x0088FC30 read and write it); engine/CTCAIScratchpad.h declares the static member under FABLE_RETAIL_CTCAISCRATCHPAD_SCRIPT_FLAGS.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCAISCRATCHPAD_SCRIPT_FLAGS
#include "engine/ETCInterfaceType.h"
#include "engine/CTCAIScratchpad.h"

class CGameScriptInterface;

bool CGameScriptInterface::GetCheapHeadLooking()
{
    bool r;
    *(unsigned char*)&r = *(unsigned char*)&CTCAIScratchpad::CheapHeadLooking;
    return r;
}