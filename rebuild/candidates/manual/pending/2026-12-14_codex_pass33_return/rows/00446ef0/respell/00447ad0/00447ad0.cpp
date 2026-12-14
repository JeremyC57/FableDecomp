// Leaf: ??_GCInputTypeXboxPadButtonEvent@@UAEPAXI@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CONTROL_SCHEME_PASS32
#include "engine/CInputTypeXboxPadButtonEvent.h"
#include <new>
namespace {
// Referencing the ordinary compiler-generated copy constructor emits the
// complete eight-slot derived vtable and its selectable scalar deleting thunk.
static void CopyEvent(void* destination,const CInputTypeXboxPadButtonEvent& original)
{
    new (destination) CInputTypeXboxPadButtonEvent(original);
}
typedef void (*Copy)(void*,const CInputTypeXboxPadButtonEvent&);
static Copy const& copy = &CopyEvent;
}
