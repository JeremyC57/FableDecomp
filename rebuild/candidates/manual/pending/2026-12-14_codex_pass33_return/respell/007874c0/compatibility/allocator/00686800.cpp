// Leaf: ??0CTCBase@@QAE@AAVCThing@@@Z
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
CTCBase::CTCBase(CThing& thing)
    : ParentThing(&thing), ToBeRemoved(false), IsInGlobalUpdateTCs(false)
{
}
CTCBase::~CTCBase()
{
}
