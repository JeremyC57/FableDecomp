// Leaf: ??$sort_heap@PAU?$pair@VCCharString@@VCScriptInfo@@@std@@V?$CKeyPairCompareLess@VCCharString@@VCScriptInfo@@@@@std@@YIXPAU?$pair@VCCharString@@VCScriptInfo@@@0@0V?$CKeyPairCompareLess@VCCharString@@VCScriptInfo@@@@@Z
// void __fastcall std::sort_heap<struct std::pair<class CCharString, class CScriptInfo> *, class CKeyPairCompareLess<class CCharString, class CScriptInfo>>(struct std::pair<class CCharString, class CScriptInfo> *, struct std::pair<class CCharString, class CScriptInfo> *, class CKeyPairCompareLess<class CCharString, class CScriptInfo>)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CB6F10.
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_SORT_HEAP_BODY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_LOADGAMESTATE
#define FABLE_RETAIL_CQUESTMANAGER_ACTIVATEMULTIPLEQUESTS
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CScriptInfo.h"
#include "engine/CScriptInfoManager.h"
#include "engine/CQuestManager.h"
#include "engine/CVectorMap.h"
template void __fastcall std::sort_heap<std::pair<CCharString, CScriptInfo> *, CKeyPairCompareLess<CCharString, CScriptInfo> >(std::pair<CCharString, CScriptInfo> *, std::pair<CCharString, CScriptInfo> *, CKeyPairCompareLess<CCharString, CScriptInfo>);
