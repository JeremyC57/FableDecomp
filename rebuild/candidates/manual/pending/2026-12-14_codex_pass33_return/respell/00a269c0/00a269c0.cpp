// Leaf: ?GetAnimationStats@C3DAnimationInfo@@QBE?AV?$CCountedPointer@$$CBVC3DAnimationStats@@@@XZ
// Flags: /O2 /Oy /W3
// Ego_r 00B65F70, FableWin 0313EEE0. The member is const, Data is mutable.
#define FABLE_RETAIL_C3DANIMATIONINFO
#define FABLE_RETAIL_C3DANIMATIONINFO_BUILD
#define FABLE_RETAIL_C3DANIMATION2
#define FABLE_RETAIL_CRESOURCE_TOUCHRESOURCE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CMOVABLERESOURCEMEMORYPOOL
#define FABLE_RETAIL_CCHARSTRING
#include "fable_compiler.h"
#include "engine/C3DAnimationInfo.h"
#include "engine/CResourceList.h"
#include "engine/C3DAnimation2.h"

CCountedPointer<const C3DAnimationStats> C3DAnimationInfo::GetAnimationStats() const
{
    if (Data.IsNull() || Data->SharedAnimation.IsNull()) {
        if (Data.IsNull() || Data->FileData.IsNull())
            BeginLoading(true);
        Data->RemoveFromResourceList();
        Data->BuildSharedAnimation();
    }
    Data->TouchResource();
    return Data->SharedAnimation;
}
