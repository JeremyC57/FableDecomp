// std::vector<NThingManager::CEntityRuntimePersistence::CEntityScriptInfo>::_M_fill_insert(iterator pos, size_type n, const T& x) -- STLport insert of n copies of an entity script persistence record
// Leaf: ?_M_fill_insert@?$vector@VCEntityScriptInfo@CEntityRuntimePersistence@NThingManager@@V?$allocator@VCEntityScriptInfo@CEntityRuntimePersistence@NThingManager@@@std@@@std@@QAEXPAVCEntityScriptInfo@CEntityRuntimePersistence@NThingManager@@IABV345@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0052C300, 346 bytes, `ret 0Ch`. Callers: 0x005248B0, 0x0052C630.
// Callees: __uninitialized_copy @ 0x0052BBE0, __copy_backward @ 0x0052B640, fill @ 0x0052BCA0, __uninitialized_fill_n @ 0x0052B510, _M_insert_overflow @ 0x0052C150.
// Layout: CEntityScriptInfo (Ego_r.pdb, 24 bytes): Script +0x00, SaveData +0x04, UncompressedSize +0x10, Valid +0x14.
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
template void std::vector<TElement>::_M_fill_insert(TElement*, unsigned int, const TElement&);
