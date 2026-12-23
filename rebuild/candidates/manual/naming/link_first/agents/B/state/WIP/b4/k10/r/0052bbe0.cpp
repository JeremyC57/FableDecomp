// std::__uninitialized_copy<const CEntityScriptInfo*, CEntityScriptInfo*>(first, last, result, const __false_type&) -- STLport uninitialized copy of NThingManager::CEntityRuntimePersistence::CEntityScriptInfo records: copy-construct each source element into raw storage from result on, return the end of the constructed range
// Leaf: ??$__uninitialized_copy@PAVCEntityScriptInfo@CEntityRuntimePersistence@NThingManager@@PAV123@@std@@YIPAVCEntityScriptInfo@CEntityRuntimePersistence@NThingManager@@PAV123@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0052BBE0, 145 bytes, `ret 8` (/Gr `__fastcall`: first in ecx, last in edx; result and
//   the `__false_type` reference on the stack).
// Callees: CCharString copy ctor 0x0099EC30, malloc 0x00BFEA0E and memmove 0x00BFEAE6 (the inlined STLport
//   vector<unsigned char> copy constructor: `_Vector_base(n, alloc)` + the trivial `__copy_trivial` memmove).
// Callers: 0x0052C1AA, 0x0052C217, 0x0052C39A, 0x0052C3F4 (vector<CEntityScriptInfo>::operator= / insert paths).
// Label correction: catalogued as "CCharStringVector_CopyAssign"; it is STLport `__uninitialized_copy` for a non-POD element.
// Layout: CEntityScriptInfo (Ego_r.pdb, 24 bytes in retail): Script +0x00, SaveData +0x04 (CArray<unsigned char> = STLport
//   vector: start +4, finish +8, end of storage +0xc), UncompressedSize +0x10, Valid +0x14.
// Shape: STLport 4.x `_ForwardIter __cur = __result; for ( ; __first != __last; ++__first, ++__cur) _Construct(&*__cur,
//   *__first); return __cur;` (the try/unwind pair compiles away). `_Construct` is the null-tested placement new; the
//   implicit CEntityScriptInfo copy constructor inlines the vector copy: `_M_start = _M_finish = _M_end_of_storage = 0`
//   with `mov eax,0` (keeps the size compare's flags), the malloc of the byte count unless zero, start/finish/end set, then
//   the memmove of the source bytes. VC strength-reduces the destination into a second pointer at element + 8
//   (`[esi-4]`, `[esi]`, `[esi+4]`). An explicit instantiation emits only this function.
// Form: explicit instantiation of the shared template on the real element type.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_CCHARSTRING
#include "stlport/fable_containers.h"
#include "engine/NThingManager_CEntityRuntimePersistence.h"
typedef NThingManager::CEntityRuntimePersistence::CEntityScriptInfo TElement;
template TElement* __fastcall std::__uninitialized_copy<TElement*,TElement*>(TElement*, TElement*, TElement*, const std::__false_type&);
