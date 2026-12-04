// Leaf: ?AddToDeadList@CThingManager@@QAEXAAVCThing@@@Z
#define FABLE_RETAIL_CTHINGMANAGER_ADDDEADLIST
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTHINGMANAGER
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "engine/CThingManager.h"

void CThingManager::AddToDeadList(CThing& thing)
{
    DeadThingList.push_back(&thing);
}
