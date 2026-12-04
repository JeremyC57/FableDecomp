// Leaf: ?RemoveFromRenderList@CThingManager@@QAEXAAVCThing@@@Z
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTHINGMANAGER
#define FABLE_RETAIL_CTHINGMANAGER_ADDDEADLIST
#define FABLE_RETAIL_CTHINGMANAGER_ADDTORENDERLIST
#define FABLE_RETAIL_CTHING
#include "engine/CThing.h"
#include "engine/CThingManager.h"

void CThingManager::RemoveFromRenderList(CThing& thing)
{
    if (thing.RenderListNext || thing.RenderListPrev || RenderList.Head == &thing) {
        if (RenderList.Head == &thing)
            RenderList.Head = thing.RenderListNext;
        if (RenderList.Tail == &thing)
            RenderList.Tail = thing.RenderListPrev;
        if (thing.RenderListNext)
            thing.RenderListNext->RenderListPrev = thing.RenderListPrev;
        if (thing.RenderListPrev)
            thing.RenderListPrev->RenderListNext = thing.RenderListNext;
        thing.RenderListNext = 0;
        thing.RenderListPrev = 0;
    }
}
