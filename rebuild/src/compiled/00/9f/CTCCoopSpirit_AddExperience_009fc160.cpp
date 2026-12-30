// Leaf: ?IncrementFrameCounter@CResourceList@@QAEXK@Z
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCELIST_INCREMENTFRAMECOUNTER_ONE
#include "engine/CResourceList.h"
void CResourceList::IncrementFrameCounter(unsigned long a){ CurrentFrame += a; }
