// std::__copy<const CEntityScriptInfo*, CEntityScriptInfo*, int>(first, last, result, const random_access_iterator_tag&, int*) -- STLport random-access copy of NThingManager::CEntityRuntimePersistence::CEntityScriptInfo records: assign (last - first) elements
// Leaf: ??$__copy@PBVCEntityScriptInfo@CEntityRuntimePersistence@NThingManager@@PAV123@H@std@@YIPAVCEntityScriptInfo@CEntityRuntimePersistence@NThingManager@@PBV123@0PAV123@ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0052B5E0, 91 bytes, `__fastcall`, `ret 0Ch`.
// Callees: CCharString::operator= 0x0099EFB0, vector<unsigned char>::operator= 0x005295B0 (the implicit operator= of the element is inline).
// Callers: 0x0052BB2C (the `copy()` front end 0x0052BB20), 0x0052C0CB / 0x0052C101 (vector<CEntityScriptInfo>::operator=).
// 0x0052BD10 is the non-const instantiation with the same bytes (retail has no identical-code folding).
// Form: explicit instantiation of the shared template on the real element type, as in 0x0052BD10.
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
template TElement* __fastcall std::__copy<const TElement*, TElement*, int>(const TElement*, const TElement*, TElement*, const std::random_access_iterator_tag&, int*);
