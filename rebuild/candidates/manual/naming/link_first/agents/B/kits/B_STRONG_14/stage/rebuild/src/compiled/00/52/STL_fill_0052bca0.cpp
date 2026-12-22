// std::fill(NThingManager::CEntityRuntimePersistence::CEntityScriptInfo* first, NThingManager::CEntityRuntimePersistence::CEntityScriptInfo* last, const NThingManager::CEntityRuntimePersistence::CEntityScriptInfo& value) -- assign one entity-script save record to every element of a range
// Leaf: ??$fill@PAVCEntityScriptInfo@CEntityRuntimePersistence@NThingManager@@V123@@std@@YIXPAVCEntityScriptInfo@CEntityRuntimePersistence@NThingManager@@0ABV123@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0052BCA0, 62 bytes, `__fastcall` (first ecx, last edx, value pointer
//   on the stack), `ret 4`.
// Identity: 24-byte stride = {CCharString +0 (0x0099EFB0), 12-byte member +4 assigned through 0x005295B0 (a vector
//   operator= over 1-byte elements: malloc of the byte count), long +0x10, bool +0x14}: Ego_r.pdb
//   NThingManager::CEntityRuntimePersistence::CEntityScriptInfo {CCharString Script; CArray<unsigned char> SaveData;
//   long UncompressedSize; bool Valid} with the retail 12-byte CArray; the neighbouring _Cons_val<...CEntityScriptInfo>
//   0x0052B4E0 shares the family. The manifest's "CSymbolMap::CSymbolInfo" is propagated (CSymbolInfo is 12 bytes).
//   One caller, 0x0052C410.
// Callees: CCharString::operator= @ 0x0099EFB0, CArray<unsigned char>::operator= @ 0x005295B0.
// Shape: STLport fill with CEntityScriptInfo's implicit operator= inline, member by member; &val.SaveData hoisted.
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
template void __fastcall std::fill<TElement*,TElement>(TElement*, TElement*, const TElement&);
