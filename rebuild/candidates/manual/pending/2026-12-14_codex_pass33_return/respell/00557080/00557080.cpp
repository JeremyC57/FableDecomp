// Leaf: ?Update@CRedefinerList@NUISystem@@UAEXM@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_REDEFINER_KEY_LIST_PASS33
#define FABLE_RETAIL_CSCROLLABLELIST_VISIBLELIST
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CUIDEF
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CONST_FRONT
#define FABLE_RETAIL_STLP_MAP
#include "engine/NUISystem_CUIDef.h"
#include "engine/CDefPointer.h"
#include "engine/NUISystem_CRedefinerList.h"

void NUISystem::CRedefinerList::Update(float deltaTime)
{
    CScrollableList::Update(deltaTime);
    if (FadeOutTime > 0.0f) {
        FadeOutTime -= deltaTime;
        if (FadeOutTime <= 0.0f) {
            FadeOutTime = 0.0f;
            if (RefreshAfterFade)
                BuildKeyList();
            else
                ClearList();
        }
    }
}
