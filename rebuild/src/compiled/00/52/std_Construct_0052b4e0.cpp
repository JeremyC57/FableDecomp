// std::_Construct<T, T>(T*, const T&), T = NThingManager::CEntityRuntimePersistence::CEntityScriptInfo -- STLport 4.6 _construct.h: null-tested placement copy of an entity script record: script string, save-data array, size, valid flag
// Leaf: ??$_Construct@VCEntityScriptInfo@CEntityRuntimePersistence@NThingManager@@V123@@std@@YIXPAVCEntityScriptInfo@CEntityRuntimePersistence@NThingManager@@ABV123@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0052B4E0, __fastcall (destination ecx, source edx); unreferenced in retail (no call, no data).
// Identity: followed by __uninitialized_fill_n of the same class (0x0052B510).
// Name: no PDB lists this instance; spelled <T, T> as every landed _Construct row (STLport).
// Callee: ??0CCharString@@QAE@ABV0@@Z 0x0099EC30.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#include "engine/NThingManager_CEntityRuntimePersistence.h"
#include "stlport/fable_containers.h"
typedef NThingManager::CEntityRuntimePersistence::CEntityScriptInfo Value;
template void __fastcall std::_Construct(Value*, const Value&);
