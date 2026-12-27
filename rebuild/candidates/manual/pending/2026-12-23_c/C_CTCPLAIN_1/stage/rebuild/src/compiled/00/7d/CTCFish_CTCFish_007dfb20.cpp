// CTCFish::CTCFish(CThing& thing) -- length, weight and speed drawn between the least and the greatest value of the definition
// Leaf: ??0CTCFish@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007DFB20, 292 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CTCBase::CTCBase 0x00686800, GetSubDef<CFishDef> 0x007B2600, CTCBase::GetPWorldSeed 0x00686DA0, ftol2 0x00BFEA70, GFROR13 0x00497890.
// Class table: 0x0126FD2C.
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE_WORLDSEED
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CFISHDEF_VIRTUAL_MODEL
#define FABLE_RETAIL_VT_CTCFISH
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CFishDef.h"
#include "engine/GFRandom.h"
#include "engine/CTCFish.h"

CTCFish::CTCFish(CThing& thing)
    : CTCBase(thing)
{
    ParentThing->PeekBaseDef().GetSubDef(&PDef);
    Length = PDef->MinLength + (float)GFRandom((unsigned long)PDef->MaxLength, GetPWorldSeed());
    Weight = PDef->MinWeight + (float)GFRandom((unsigned long)PDef->MaxWeight, GetPWorldSeed());
    Speed = PDef->MinSpeed + (float)GFRandom((unsigned long)PDef->MaxSpeed, GetPWorldSeed());
}
