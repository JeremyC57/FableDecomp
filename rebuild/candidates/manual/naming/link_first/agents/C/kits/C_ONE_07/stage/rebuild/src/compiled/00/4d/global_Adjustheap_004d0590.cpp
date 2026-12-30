// Leaf: ??$__adjust_heap@PAU?$pair@MVCCharString@@@std@@HU12@V?$CKeyPairCompareLess@MVCCharString@@@@@std@@YIXPAU?$pair@MVCCharString@@@0@HHU10@V?$CKeyPairCompareLess@MVCCharString@@@@@Z
// Flags: /Gr
// void __fastcall std::__adjust_heap<struct std::pair<float, class CCharString> *, int, struct std::pair<float, class CCharString>, class CKeyPairCompareLess<float, class CCharString>>(struct std::pair<float, class CCharString> *, int, int, struct std::pair<float, class CCharString>, class CKeyPairCompareLess<float, class CCharString>)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004D0590.
#define FABLE_RETAIL_STLP_DECAL_HEAP
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#include "fable_string.h"
#include "engine/CScriptInfo.h"
#include "engine/CVectorMap.h"
template void __fastcall std::__adjust_heap<std::pair<float, CCharString> *, int, std::pair<float, CCharString>, CKeyPairCompareLess<float, CCharString> >(std::pair<float, CCharString> *, int, int, std::pair<float, CCharString>, CKeyPairCompareLess<float, CCharString>);
