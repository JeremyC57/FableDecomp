// StaticInitialization::Initialize_LOCAL_HEAP_CEngineLightingManager__ManagerShadowedSpotLight() -- Initialize the fixed lighting object heap.
// Leaf: _$E1
// Identity: probable. Own RTTI CDynamicObjectHeap<56,16> and global01437450; own lighting allocation consumers corroborate element type/size. FableWin nameset contains dynamic initializer for LOCAL_HEAP_CEngineLightingManager__ManagerShadowedSpotLight. CDynamicObjectHeapBase ctor00f36c60, base20, FreeList20, StartBlock24, sixteen entries stride56, NextEntry920, grow byte924. Base RefCountedRelease00f36ca0 dispatches slot1; base vtable slot1 is purecall.
// Layout: the engine header's CDynamicObjectHeap, with its inline constructor and destructor. The atexit thunk of this TU (`_$E2`) expands the destructor.
#define FABLE_RETAIL_CDYNAMICOBJECTHEAP_CTOR_INLINE
#define FABLE_RETAIL_CDYNAMICOBJECTHEAP_DTOR_INLINE
#include "engine/CDynamicObjectHeap.h"
CDynamicObjectHeap<56,16> LOCAL_HEAP_CEngineLightingManager__ManagerShadowedSpotLight(true);