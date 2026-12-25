// CSummonableCreatureDef::Transfer(CPersistContext& context) -- persist Rank and SummonedBrain
// Leaf: ?Transfer@CSummonableCreatureDef@@UAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DE891.
// Name: slot 18 of the class table 0x0123C3A4; Ego_r.pdb 0x004F9070, FableWin.pdb 0x01BAEB46.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CSummonableCreatureDef.h"
#pragma optimize("s", on)
class CPersistContext { public:
    template <class T> void Transfer(T& value);
};

void CSummonableCreatureDef::Transfer(CPersistContext& context)
{
    context.Transfer(Rank);
    context.Transfer(SummonedBrain);
}
