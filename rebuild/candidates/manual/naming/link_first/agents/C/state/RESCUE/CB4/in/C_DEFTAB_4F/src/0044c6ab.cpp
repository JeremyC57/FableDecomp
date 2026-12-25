// CExplosiveTrailDef::GetSizeofClass() -- the size of the class
// Leaf: ?GetSizeofClass@CExplosiveTrailDef@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0044C6AB.
// Name: slot 20 of the class table 0x01232B54; FableWin.pdb 0x0194FBCF (one PDB).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CEXPLOSIVETRAILDEF_ALLOC
#define FABLE_RETAIL_CEXPLOSIVETRAILDEF_DEF_VIRTUALS
#define FABLE_RETAIL_EXPLOSIVE_TRAIL_UPDATE_PASS28
#include "fable_string.h"
#include "engine/CExplosiveTrailDef.h"
#pragma optimize("s", on)

unsigned long CExplosiveTrailDef::GetSizeofClass()
{
    return sizeof(CExplosiveTrailDef);
}
