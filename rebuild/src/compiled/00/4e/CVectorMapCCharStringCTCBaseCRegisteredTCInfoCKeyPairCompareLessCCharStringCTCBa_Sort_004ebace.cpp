// Leaf: ?Sort@?$CVectorMap@VCCharString@@VCRegisteredTCInfo@CTCBase@@V?$CKeyPairCompareLess@VCCharString@@VCRegisteredTCInfo@CTCBase@@@@@@QAEXXZ
// public: void __thiscall CVectorMap<class CCharString, class CTCBase::CRegisteredTCInfo, class CKeyPairCompareLess<class CCharString, class CTCBase::CRegisteredTCInfo>>::Sort(void)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004EBACE.
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CVECTORMAP_SORT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE_REGISTRY
#include "fable_string.h"
#include "engine/CVectorMap.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCBase.h"
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
template void CVectorMap<CCharString, CTCBase::CRegisteredTCInfo>::Sort();
