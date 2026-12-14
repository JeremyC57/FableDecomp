// Leaf: ?PopCurrentSourceDef@CTCOpinionSource@@QAE_NXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_OPINION_SOURCE_POP_PASS33
#define FABLE_RETAIL_CTCOPINIONSOURCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_BERSERK_CLEANUP_PASS29
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCOpinionSource.h"
#include "engine/COpinionReactionManager.h"

bool CTCOpinionSource::PopCurrentSourceDef()
{
    if (!DefStack.empty()) {
        DefStack.pop_back();
        if (!DefStack.empty())
            SetupFromDef(DefStack.back());
        return true;
    }
    return false;
}
