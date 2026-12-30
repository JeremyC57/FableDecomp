// Leaf: ??$__pop_heap@PAU?$pair@VCCharString@@VCScriptInfo@@@std@@U12@V?$CKeyPairCompareLess@VCCharString@@VCScriptInfo@@@@H@std@@YIXPAU?$pair@VCCharString@@VCScriptInfo@@@0@00U10@V?$CKeyPairCompareLess@VCCharString@@VCScriptInfo@@@@PAH@Z
// void __fastcall std::__pop_heap<struct std::pair<class CCharString, class CScriptInfo> *, struct std::pair<class CCharString, class CScriptInfo>, class CKeyPairCompareLess<class CCharString, class CScriptInfo>, int>(struct std::pair<class CCharString, class CScriptInfo> *, struct std::pair<class CCharString, class CScriptInfo> *, struct std::pair<class CCharString, class CScriptInfo> *, struct std::pair<class CCharString, class CScriptInfo>, class CKeyPairCompareLess<class CCharString, class CScriptInfo>, int *)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CB6B00.
#define FABLE_RETAIL_STLP_HEAP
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
template void __fastcall std::__pop_heap<std::pair<CCharString, CScriptInfo> *, std::pair<CCharString, CScriptInfo>, CKeyPairCompareLess<CCharString, CScriptInfo>, int>(std::pair<CCharString, CScriptInfo> *, std::pair<CCharString, CScriptInfo> *, std::pair<CCharString, CScriptInfo> *, std::pair<CCharString, CScriptInfo>, CKeyPairCompareLess<CCharString, CScriptInfo>, int *);
