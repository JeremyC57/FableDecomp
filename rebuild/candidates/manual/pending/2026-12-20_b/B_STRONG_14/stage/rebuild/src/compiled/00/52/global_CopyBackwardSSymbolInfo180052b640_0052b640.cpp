// std::__copy_backward(CEntityScriptInfo* first, last, result, const random_access_iterator_tag&, int*) -- STLport backward copy of entity script persistence records (24 bytes)
// Leaf: ??$__copy_backward@PAVCEntityScriptInfo@CEntityRuntimePersistence@NThingManager@@PAV123@H@std@@YIPAVCEntityScriptInfo@CEntityRuntimePersistence@NThingManager@@PAV123@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0052B640, length 91 bytes (+ int3 padding), `__fastcall`, `ret 0Ch`.
// Callees: CCharString::operator= @ 0x0099EFB0, CArray<unsigned char>::operator= @ 0x005295B0 (the implicit operator= of the element is inline).
// Caller: 0x0052C300 (_M_fill_insert).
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
template TElement* __fastcall std::__copy_backward<TElement*,TElement*,int>(TElement*, TElement*, TElement*, const std::random_access_iterator_tag&, int*);
