// std::__copy(CEntityScriptInfo* first, last, result, const random_access_iterator_tag&, int*) -- STLport forward copy of entity script persistence records (24 bytes)
// Leaf: ??$__copy@PAVCEntityScriptInfo@CEntityRuntimePersistence@NThingManager@@PAV123@H@std@@YIPAVCEntityScriptInfo@CEntityRuntimePersistence@NThingManager@@PAV123@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0052BD10, 91 bytes, `__fastcall`, `ret 0Ch`.
// Callees: CCharString::operator= 0x0099EFB0, vector<unsigned char>::operator= 0x005295B0 (the implicit operator= of the element is inline).
// Callers: vector erase, among them 0x005236F0, 0x0052C580, 0x0052C630. 0x0052B5E0 is the const instantiation with the same bytes.
// Form: explicit instantiation of the shared template on the real element type.
#define FABLE_RETAIL_CARRAY_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_BASE_PASS22
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_SWAP
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_CCHARSTRING
#include "stlport/fable_containers.h"
#include "engine/NThingManager_CEntityRuntimePersistence.h"
typedef NThingManager::CEntityRuntimePersistence::CEntityScriptInfo TElement;
template TElement* __fastcall std::__copy<TElement*, TElement*, int>(TElement*, TElement*, TElement*, const std::random_access_iterator_tag&, int*);
