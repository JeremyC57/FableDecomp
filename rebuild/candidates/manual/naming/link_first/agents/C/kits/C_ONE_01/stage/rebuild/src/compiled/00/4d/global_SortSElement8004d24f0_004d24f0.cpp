// Leaf: ??$sort@PAU?$pair@MVCCharString@@@std@@V?$CKeyPairCompareLess@MVCCharString@@@@@std@@YIXPAU?$pair@MVCCharString@@@0@0V?$CKeyPairCompareLess@MVCCharString@@@@@Z
// void __fastcall std::sort<struct std::pair<float, class CCharString> *, class CKeyPairCompareLess<float, class CCharString>>(struct std::pair<float, class CCharString> *, struct std::pair<float, class CCharString> *, class CKeyPairCompareLess<float, class CCharString>)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004D24F0.
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_SORT_FASTCALL_BODY
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CScriptInfo.h"
#include "engine/CVectorMap.h"
template void __fastcall std::sort<std::pair<float, CCharString> *, CKeyPairCompareLess<float, CCharString> >(std::pair<float, CCharString> *, std::pair<float, CCharString> *, CKeyPairCompareLess<float, CCharString>);
