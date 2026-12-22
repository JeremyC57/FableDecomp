// std::vector<NThingManager::CEntityRuntimePersistence::CEntityScriptInfo>::_M_insert_overflow(iterator pos, const T& x, const __false_type&, size_type fill_len, bool atend) -- STLport grow and insert
// Flags: /O2 /Oy /Gr
// Leaf: ?_M_insert_overflow@?$vector@VCEntityScriptInfo@CEntityRuntimePersistence@NThingManager@@V?$allocator@VCEntityScriptInfo@CEntityRuntimePersistence@NThingManager@@@std@@@std@@IAEXPAVCEntityScriptInfo@CEntityRuntimePersistence@NThingManager@@ABV345@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0052C150. Caller: 0x0052C300 (_M_fill_insert).
// Callees: __uninitialized_copy @ 0x0052BBE0, __uninitialized_fill_n @ 0x0052B510, __destroy_aux @ 0x0052BD70.
// Layout: CEntityScriptInfo (Ego_r.pdb, 24 bytes): Script +0x00, SaveData +0x04, UncompressedSize +0x10, Valid +0x14.
// Form: explicit instantiation of the shared template on the real element type.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_CCHARSTRING
#include "stlport/fable_containers.h"
#include "engine/NThingManager_CEntityRuntimePersistence.h"
typedef NThingManager::CEntityRuntimePersistence::CEntityScriptInfo TElement;
template void std::vector<TElement>::_M_insert_overflow(TElement*, const TElement&, const std::__false_type&, unsigned int, bool);
