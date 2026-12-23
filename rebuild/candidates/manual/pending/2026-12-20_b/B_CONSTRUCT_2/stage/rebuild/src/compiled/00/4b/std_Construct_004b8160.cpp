// std::_Construct<T, T>(T*, const T&), T = std::pair<CCharString, NQuestManager::CRuntimeQuestPersistence::CPersistInfo> -- STLport 4.6 _construct.h: null-tested placement copy of a named persist record: key, quest name and script strings
// Leaf: ??$_Construct@U?$pair@VCCharString@@VCPersistInfo@CRuntimeQuestPersistence@NQuestManager@@@std@@U12@@std@@YIXPAU?$pair@VCCharString@@VCPersistInfo@CRuntimeQuestPersistence@NQuestManager@@@0@ABU10@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004B8160, __fastcall (destination ecx, source edx); unreferenced in retail (no call, no data).
// Identity: the group's __uninitialized_copy / __uninitialized_fill_n of the same pair stand at 0x004B8210 / 0x004B8260.
// Name: FableWin.pdb lists the instance (Dinkumware arguments <T, const T&>); spelled <T, T> as every landed _Construct row (STLport).
// Callee: ??0CCharString@@QAE@ABV0@@Z 0x0099EC30.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_REGIONLOCK
#define FABLE_RETAIL_CQUESTMANAGER_LOADGAMESTATE
#define FABLE_RETAIL_CQUESTMANAGER_ACTIVATEMULTIPLEQUESTS
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
class CScriptInfo;
class CScriptDataBase;
class CScriptInfoManager;
#include "engine/CArray.h"
#include "engine/CVectorMap.h"
#include "engine/CQuestManager.h"
#include "stlport/fable_containers.h"
typedef std::pair<CCharString, NQuestManager::CRuntimeQuestPersistence::CPersistInfo> Value;
template void __fastcall std::_Construct(Value*, const Value&);
