// std::__destroy_aux<CEntityScriptInfo*>(first, last, const __false_type&) -- STLport range destroy of NThingManager::CEntityRuntimePersistence::CEntityScriptInfo records: run each element's destructor from first to last (free the SaveData buffer, destroy the Script string)
// Leaf: ??$__destroy_aux@PAVCEntityScriptInfo@CEntityRuntimePersistence@NThingManager@@@std@@YIXPAVCEntityScriptInfo@CEntityRuntimePersistence@NThingManager@@0ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0052BD70, 51 bytes, `ret 4` (/Gr `__fastcall`: first in ecx, last in edx, the
//   `__false_type` reference on the stack).
// Callees: free 0x00BFEA14 (the STLport malloc allocator's deallocate in ~_Vector_base), ~CCharString 0x0099EAE0.
// Callers: 17 sites in the CThingManager TU, among them the landed NThingManager::CEntityRuntimePersistence::Clear
//   0x005236F0 (as `Destroy_0052bd70`) and vector<CEntityScriptInfo>::operator= 0x0052C0DA.
// Label correction: catalogued as "_Copy_backward<CPixelFormat*,CPixelFormat*>" (propagated); it is STLport `__destroy_aux`
//   (the body `_Destroy(first, last)` reaches for a non-trivial element).
// Layout: CEntityScriptInfo (Ego_r.pdb, 24 bytes in retail): Script +0x00, SaveData +0x04 (CArray<unsigned char> = STLport
//   vector: start +4, finish +8, end of storage +0xc), UncompressedSize +0x10, Valid +0x14.
// Shape: STLport 4.x `for ( ; __first != __last; ++__first) _Destroy(&*__first);` with the implicit ~CEntityScriptInfo
//   inlined: ~vector<unsigned char> (trivial element destroy, then ~_Vector_base's `if (_M_start != 0) deallocate`) and the
//   out-of-line ~CCharString. An explicit instantiation emits only this function.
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
template void __fastcall std::__destroy_aux<TElement*>(TElement*, TElement*, const std::__false_type&);
