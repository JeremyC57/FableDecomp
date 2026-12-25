// Leaf: ?GetSizeofClass@CExplosiveTrailDef@@UAEKXZ
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CEXPLOSIVETRAILDEF_ALLOC
#define FABLE_RETAIL_CEXPLOSIVETRAILDEF_DEF_VIRTUALS
#define FABLE_RETAIL_EXPLOSIVE_TRAIL_UPDATE_PASS28
#include "fable_string.h"
#include "engine/CExplosiveTrailDef.h"
#pragma optimize("s",on)

#include "engine/CExplosiveTrailDef.h"  // retyped onto the PDB layout; byte parity re-verified
unsigned long CExplosiveTrailDef::GetSizeofClass()
{
    (void)this;
    return 0x4c;
}
