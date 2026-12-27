// CTavernDef::Transfer(CPersistContext& context) -- persist BedCost
// Leaf: ?Transfer@CTavernDef@@UAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DE9F3.
// Name: slot 18 of the class table 0x0123CA8C; Ego_r.pdb 0x004F6AF0, FableWin.pdb 0x01BB1EDC.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BED_USE_PASS28
#define FABLE_RETAIL_CTAVERNDEF_ALLOC
#include "fable_string.h"
#include "engine/CTavernDef.h"
#pragma optimize("s", on)
class CPersistContext { public:
    template <class T> void Transfer(T& value);
};

void CTavernDef::Transfer(CPersistContext& context)
{
    context.Transfer(BedCost);
}
