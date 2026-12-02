// CEnginePrimitiveHandle::Clear() -- notify a uniquely held primitive before releasing its counted reference.
// Leaf: ?Clear@CEnginePrimitiveHandle@@QAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#include "engine/CEnginePrimitiveHandle.h"

namespace {
// Fidelity: scaffolding, not retail. Taking the inline member's address emits the shared 0x0041BE70 definition.
void (CEnginePrimitiveHandle::*ReferencePrimitiveHandleClear())()
{
    return &CEnginePrimitiveHandle::Clear;
}
}
