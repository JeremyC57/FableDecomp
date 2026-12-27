// CTCShapeManager::~CTCShapeManager() -- unregister from the global shape-manager vector (remove + erase), reset the selection, destroy the shape list
// Leaf: ??1CTCShapeManager@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00762110, 174 bytes (+int3 pad to 176), plain `ret`.
// Identity: stores CTCShapeManager's vtable 0x0126A2A4; only caller is its scalar deleting destructor 0x00765810
//   (vtable slot 0). Ego_r.pdb ??1CTCShapeManager@@UAE@XZ. The catalog's "CEngineSubPrimitive2DClockSprite_Destructor"
//   is an autoname.
// Callees: STLport __find<CTCShapeManager**, CTCShapeManager*>(first, last, val, const random_access_iterator_tag&)
//   @ 0x007640F0 (/Gr), memmove @ 0x00BFEAE6, __destroy_aux<CCountedPointer<NShape::CShape>*>(first, last,
//   const __false_type&) @ 0x00764C40 (/Gr), free @ 0x00BFEA14, CTCBase::~CTCBase @ 0x00686830.
// Shape: `RegisteredInstantiations.erase(remove(begin(), end(), this))` with STLport remove/remove_copy inline (the remove
//   value is `this` kept in esi; the global finish is re-read after every element store, the copy loop runs against
//   the saved last in ebx) and the single-element erase inline (`__copy_trivial` memmove when position + 1 != end,
//   then --finish); `SelectedShape = PersistantShapes.end()`; the member vector's destructor (`_Destroy` through the
//   out-of-line __destroy_aux, then `if (start) free(start)`) and the base destructor. Both empty tag temporaries share
//   the frame byte at [esp+0Fh] next to the remove value's slot; the two tag-taking COMDATs have same-TU
//   auto_inline(off) bodies that never touch the tag.
// Layout: as the constructor 0x00762090 (PersistantShapes +0x0C, SelectedShape +0x18).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCSHAPEMANAGER_DRAWSHAPES
#define FABLE_RETAIL_CTCSHAPEMANAGER_ONSERIALISE
#define FABLE_RETAIL_CTCSHAPEMANAGER_VSLOTS
#define FABLE_RETAIL_CTCSHAPEMANAGER_CTOR
#define FABLE_RETAIL_CTCSHAPEMANAGER_REGISTEREDINSTANTIATIONS
#define FABLE_RETAIL_STLP_VECTOR_ERASE
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_STLP_FIND_NOINLINE_BODY
#define FABLE_RETAIL_STLP_REMOVE
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CTCBase.h"
#include "engine/CTCShapeManager.h"
#include "stlport/fable_algorithm.h"

CTCShapeManager::~CTCShapeManager()
{
    RegisteredInstantiations.erase(std::remove(RegisteredInstantiations.begin(), RegisteredInstantiations.end(), this));
    SelectedShape = PersistantShapes.end();
}
