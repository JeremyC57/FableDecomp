// std::_Construct<T, T>(T*, const T&), T = CQuestManager::CActivateQuestInfo -- STLport 4.6 _construct.h: null-tested placement copy of a quest-activation record: name string, script-info pointer, two flags
// Leaf: ??$_Construct@VCActivateQuestInfo@CQuestManager@@V12@@std@@YIXPAVCActivateQuestInfo@CQuestManager@@ABV12@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004B8130, __fastcall (destination ecx, source edx); unreferenced in retail (no call, no data).
// Identity: followed by __uninitialized_copy / __uninitialized_fill_n of the same class (0x004B8190, 0x004B81D0).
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
typedef CQuestManager::CActivateQuestInfo Value;
template void __fastcall std::_Construct(Value*, const Value&);
