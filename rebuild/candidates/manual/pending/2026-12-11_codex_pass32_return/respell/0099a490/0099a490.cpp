// Leaf: ??_GCInitBaseClass@@UAEPAXI@Z
// Flags: /O2 /Oy /W3
// lib_base_class.obj. The scoped teardown calls Uninitialise before the CBaseClass destructor.
#define FABLE_RETAIL_CINITBASECLASS_VALIDATE
#define FABLE_RETAIL_CINITBASECLASS_UNINITIALISE
#define FABLE_RETAIL_CBASECLASS_INLINE_DESTRUCTOR_PASS32
#define FABLE_RETAIL_CINITBASECLASS_INLINE_UNINITIALISE_PASS32
#define FABLE_RETAIL_CINITBASECLASS_INLINE_DESTRUCTOR_PASS32
#include "engine/CInitBaseClass.h"

// An explicit placement-copy instantiation emits the concrete class's vtable.
// This is a standalone compiler emitter for the deleting destructor.
#include "stlport/fable_containers.h"
template void std::_Construct(CInitBaseClass*, const CInitBaseClass&);
