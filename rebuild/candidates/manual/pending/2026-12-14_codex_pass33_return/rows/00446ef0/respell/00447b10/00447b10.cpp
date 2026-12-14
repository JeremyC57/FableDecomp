// Leaf: ??_GCInputTypeXboxPadRightStickEvent@@UAEPAXI@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CONTROL_SCHEME_PASS32
#include "engine/CInputTypeXboxPadRightStickEvent.h"
#include <new>
namespace {
// Referencing the ordinary compiler-generated copy constructor emits the
// complete eight-slot derived vtable and its selectable scalar deleting thunk.
static void CopyEvent(void* destination,const CInputTypeXboxPadRightStickEvent& original)
{
    new (destination) CInputTypeXboxPadRightStickEvent(original);
}
typedef void (*Copy)(void*,const CInputTypeXboxPadRightStickEvent&);
static Copy const& copy = &CopyEvent;
}
