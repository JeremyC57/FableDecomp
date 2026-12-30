// Leaf: ??$__insertion_sort@PAU?$pair@VCCharString@@VCScriptInfo@@@std@@V?$CKeyPairCompareLess@VCCharString@@VCScriptInfo@@@@@std@@YIXPAU?$pair@VCCharString@@VCScriptInfo@@@0@0V?$CKeyPairCompareLess@VCCharString@@VCScriptInfo@@@@@Z
// void __fastcall std::__insertion_sort<struct std::pair<class CCharString, class CScriptInfo> *, class CKeyPairCompareLess<class CCharString, class CScriptInfo>>(struct std::pair<class CCharString, class CScriptInfo> *, struct std::pair<class CCharString, class CScriptInfo> *, class CKeyPairCompareLess<class CCharString, class CScriptInfo>)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CB6EA0.
#define FABLE_RETAIL_STLP_INSERTION_SORT_BODY
#define FABLE_RETAIL_CCHARSTRING
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CScriptInfo.h"
#include "engine/CVectorMap.h"
template void __fastcall std::__insertion_sort<std::pair<CCharString, CScriptInfo> *, CKeyPairCompareLess<CCharString, CScriptInfo> >(std::pair<CCharString, CScriptInfo> *, std::pair<CCharString, CScriptInfo> *, CKeyPairCompareLess<CCharString, CScriptInfo>);
