// CThingCreatureBase::GetSex -- LF1 link-first respell (group 1)
// Leaf: ?GetSex@CThingCreatureBase@@QBE?AW4ESex@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00661FF0
// Name (LF1 link-first, 2026-12-19): Ego_r.pdb 0x0053CE40 + FableWin.pdb 0x01D9A430 ?GetSex@CThingCreatureBase@@QBE?AW4ESex@@XZ (`mov eax,[ecx+0E0h] ; mov eax,[eax+0C0h]`: PDef->Sex); engine/CThingCreatureBase.h (FABLE_RETAIL_CTHINGCREATUREBASE_GETSEX) declares it here and landed callers bind it.
//   Was the stand-in `CountReferences`.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_GETSEX
#define FABLE_RETAIL_CTHINGCREATUREDEF_TRANSFER_PASS24
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingCreatureDef.h"
ESex CThingCreatureBase::GetSex() const
{
    return PDef->Sex;
}
