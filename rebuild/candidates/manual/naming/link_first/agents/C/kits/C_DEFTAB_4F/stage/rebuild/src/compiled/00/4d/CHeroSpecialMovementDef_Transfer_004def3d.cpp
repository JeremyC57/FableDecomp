// CHeroSpecialMovementDef::Transfer(CPersistContext& context) -- persist TotalTimeToSprintSeconds, MinimumNumberOfSecondsLeftToBeAllowedToSprint, TotalTimeToFullyRestoreSprintBarSeconds and NoSecondsToRunBeforeSprintStarts
// Leaf: ?Transfer@CHeroSpecialMovementDef@@UAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DEF3D.
// Name: slot 18 of the class table 0x0123D92C; Ego_r.pdb 0x004F727B, FableWin.pdb 0x01BBA038.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CHEROSPECIALMOVEMENTDEF
#define FABLE_RETAIL_CHEROSPECIALMOVEMENTDEF_ALLOC
#define FABLE_RETAIL_CHEROSPECIALMOVEMENTDEF_DEF_VIRTUALS
#define FABLE_RETAIL_CHEROSPECIALMOVEMENTDEF_RTTI_DECLS
#include "fable_string.h"
#include "engine/CHeroSpecialMovementDef.h"
#pragma optimize("s", on)
class CPersistContext { public:
    template <class T> void Transfer(T& value);
};

void CHeroSpecialMovementDef::Transfer(CPersistContext& context)
{
    context.Transfer(TotalTimeToSprintSeconds);
    context.Transfer(MinimumNumberOfSecondsLeftToBeAllowedToSprint);
    context.Transfer(TotalTimeToFullyRestoreSprintBarSeconds);
    context.Transfer(NoSecondsToRunBeforeSprintStarts);
}
