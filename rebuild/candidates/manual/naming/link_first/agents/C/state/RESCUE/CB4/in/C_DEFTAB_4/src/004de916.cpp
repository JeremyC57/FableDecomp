// CInterestingToVillagersDef::Transfer(CPersistContext& context) -- persist Interest
// Leaf: ?Transfer@CInterestingToVillagersDef@@UAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DE916.
// Name: slot 18 of the class table 0x0123C6D4; Ego_r.pdb 0x004F6922, FableWin.pdb 0x01BB07C3.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_FIND_INTERESTING
#include "fable_string.h"
#include "engine/CInterestingToVillagersDef.h"
#pragma optimize("s", on)
class CPersistContext { public:
    template <class T> void Transfer(T& value);
};

void CInterestingToVillagersDef::Transfer(CPersistContext& context)
{
    context.Transfer(Interest);
}
