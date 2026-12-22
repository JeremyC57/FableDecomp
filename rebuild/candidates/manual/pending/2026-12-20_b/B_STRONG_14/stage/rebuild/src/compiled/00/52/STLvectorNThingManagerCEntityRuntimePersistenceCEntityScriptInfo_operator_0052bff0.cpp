// std::vector<NThingManager::CEntityRuntimePersistence::CEntityScriptInfo>::operator=(const vector&) -- STLport vector assignment of entity script persistence records
// Flags: /O2 /Oy /W3 
// Leaf: ??4?$vector@VCEntityScriptInfo@CEntityRuntimePersistence@NThingManager@@V?$allocator@VCEntityScriptInfo@CEntityRuntimePersistence@NThingManager@@@std@@@std@@QAEAAV01@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0052BFF0. Caller: 0x00524290.
// Layout: CEntityScriptInfo (Ego_r.pdb, 24 bytes): Script +0x00, SaveData +0x04, UncompressedSize +0x10, Valid +0x14.
// Form: explicit instantiation of the shared template on the real element type.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_CCHARSTRING
#include "stlport/fable_containers.h"
#include "engine/NThingManager_CEntityRuntimePersistence.h"
typedef NThingManager::CEntityRuntimePersistence::CEntityScriptInfo TElement;
template std::vector<TElement>& std::vector<TElement>::operator=(const std::vector<TElement>&);
