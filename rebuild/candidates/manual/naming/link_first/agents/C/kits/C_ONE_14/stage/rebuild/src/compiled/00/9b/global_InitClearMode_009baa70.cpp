
// Leaf: ?InitClearMode@CPersistContext@@QAEXXZ
#define FABLE_RETAIL_CPERSISTCONTEXT_INITCLEARMODE_ONE
#include "engine/CPersistContext.h"

void CPersistContext::InitClearMode()
{
    Mode = MODE_CLEAR;
    PDefinitionManager = 0;
    UseCRCCheck = false;
}
