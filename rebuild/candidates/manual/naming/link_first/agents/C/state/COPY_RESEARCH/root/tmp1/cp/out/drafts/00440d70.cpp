// std::vector::erase(iterator first, iterator last) -- (vector<CEnginePrimitiveHandle >) STLport range erase: assign the tail [last, finish) down onto first through the out-of-line __copy, run each vacated element's virtual destructor, set finish to the copy's end, return first
// Leaf: ?erase@?$vector@
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00440D70, 77 bytes, thiscall, `ret 8`, returns first.
// Identity: vector<CEnginePrimitiveHandle > -- proven; evidence: its __copy 0x00440260 is landed as std::__copy<CEnginePrimitiveHandle*, CEnginePrimitiveHandle*, int> (the inlined CEnginePrimitiveHandle::operator=); its callers erase the primitive-handle vectors of CSubtitleRenderer::ProcessEmbeddedGraphicTags, CMiniMapDisplay::DrawMarkers, CWorld::PrepareForLoad, CTCInventoryMap/CTCInventoryQuests and the ClearAllChildPrimitives rows (struct_layouts_egor: vector<CEnginePrimitiveHandle> PrimitiveHandles / MarkerPrimitiveHandles / WeatherMaskingPrimitiveHandles / MapScreen*PrimitiveHandles); RTTI vtable 0x0122F598 .?AVCEnginePrimitiveHandle@@ (Ego_r.pdb 8 bytes).
// Label: the manifest's "Vector_EraseRange" is propagated across byte-identical bodies; this is STLport 4.6
//   `vector::erase(iterator, iterator)` (8-byte elements: `add esi,8`).
// Callees: std::__copy<CEnginePrimitiveHandle*, CEnginePrimitiveHandle*, int> @ 0x00440260 (`__fastcall`: last in ecx, finish in edx; first, the
//   `random_access_iterator_tag` reference and `(int*)0` on the stack; retail homes the empty tag in the LIVE `first`
//   slot, which VC7.1 does only when it sees the same-TU __copy body never touches the tag, so the body is visible), then CEnginePrimitiveHandle's virtual destructor (vtable slot 0, `push 0 ; call [edx]`) per destroyed element.
// Body: STLport 4.6 `pointer __i = __copy_ptrs(__last, _M_finish, __first, _TrivialAss()); _Destroy(__i, _M_finish);
//   _M_finish = __i; return __first;` with __copy_ptrs(__false_type) = `__copy(first, last, result,
//   random_access_iterator_tag(), (ptrdiff_t*)0)` and _Destroy = the __destroy_aux(__false_type) loop of `p->~T()`.
#define FABLE_RETAIL_DEF_CLASS_BASE
// Inline-budget: FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_ASSIGN_FORCEINLINE (shared header) -- erase calls __copy 0x00440260,
//   which expands the handle assignment (0x00440278..0x004402C7).
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_ASSIGN_FORCEINLINE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#include "stlport/fable_containers.h"
#include "engine/CEnginePrimitiveHandle.h"
template CEnginePrimitiveHandle* std::vector<CEnginePrimitiveHandle>::erase(CEnginePrimitiveHandle*, CEnginePrimitiveHandle*);
