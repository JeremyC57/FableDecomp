// CHeroDef::Transfer(CPersistContext& context) -- persist DefaultTitle and DefaultHeroTrainingStatus
// Leaf: ?Transfer@CHeroDef@@UAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DDEAA.
// Name: slot 18 of the class table 0x0123A904; Ego_r.pdb 0x004F87C8, FableWin.pdb 0x01B9EEDC.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CHERODEF_TYPENAME
#define FABLE_RETAIL_CHERODEF_ALLOC
#define FABLE_RETAIL_CHERODEF_VIRTUAL_MODEL
#include "fable_string.h"
#include "engine/CHeroDef.h"
#pragma optimize("s", on)
class CPersistContext { public:
    template <class T> void Transfer(T& value);
};

void CHeroDef::Transfer(CPersistContext& context)
{
    context.Transfer(DefaultTitle);
    context.Transfer(DefaultHeroTrainingStatus);
}
