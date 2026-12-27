// CTimeAppearanceFadeDef::Transfer(CPersistContext& context) -- persist FadeInStart, FadeInEnd, FadeOutStart and FadeOutEnd
// Leaf: ?Transfer@CTimeAppearanceFadeDef@@UAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DE50C.
// Name: slot 18 of the class table 0x0123B7CC; Ego_r.pdb 0x004F6717, FableWin.pdb 0x01BA86A6.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTIMEAPPEARANCEFADEDEF_ALLOC
#define FABLE_RETAIL_CTIMEAPPEARANCEFADEDEF_VIRTUAL_MODEL
#include "fable_string.h"
#include "engine/CTimeAppearanceFadeDef.h"
#pragma optimize("s", on)
class CPersistContext { public:
    template <class T> void Transfer(T& value);
};

void CTimeAppearanceFadeDef::Transfer(CPersistContext& context)
{
    context.Transfer(FadeInStart);
    context.Transfer(FadeInEnd);
    context.Transfer(FadeOutStart);
    context.Transfer(FadeOutEnd);
}
