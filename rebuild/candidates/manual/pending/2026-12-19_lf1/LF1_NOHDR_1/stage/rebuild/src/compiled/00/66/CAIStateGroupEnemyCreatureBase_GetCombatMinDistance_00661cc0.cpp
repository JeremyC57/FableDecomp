// CThingCreatureBase::GetPersonalSpaceRadius -- LF1 link-first respell (group 1)
// Leaf: ?GetPersonalSpaceRadius@CThingCreatureBase@@SIMXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00661CC0
// Name (LF1 link-first, 2026-12-19): Ego_r.pdb 0x0053CA80 + FableWin.pdb 0x01D9A840 public static ?GetPersonalSpaceRadius@CThingCreatureBase@@SIMXZ; engine/CThingCreatureBase.h (FABLE_RETAIL_CTHINGCREATUREBASE_PERSONALSPACE_PASS24) declares it here and the landed 0x006A05A0 / 0x006A0614 call it.
//   Was the stand-in _GetGlobal.
// Fidelity: the float it returns keeps the landed data stand-in g_value_0125aab8 (no PDB name found for the global).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_PERSONALSPACE_PASS24
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/CThingCreatureBase.h"
extern float g_value_0125aab8;                      // 0x0125AAB8
float __fastcall CThingCreatureBase::GetPersonalSpaceRadius()
{
    return g_value_0125aab8;
}
