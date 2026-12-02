// NUISystem::CViewport::~CViewport() -- release the drawing primitive and detach the viewport's fake children.
// Leaf: ??1CViewport@NUISystem@@UAE@XZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/NUISystem_CViewport.h"

namespace NUISystem {
CViewport::~CViewport()
{
    Handle.Clear();
    for (unsigned long i = 0; i < FakeChildren.size(); ++i)
        FakeChildren[i]->SetParentViewport(0);
}
}