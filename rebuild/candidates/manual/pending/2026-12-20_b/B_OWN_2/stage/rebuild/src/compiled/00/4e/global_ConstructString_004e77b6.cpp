// std::partial_sort(first, middle, last, comp) over pair<CCharString, CTCBase::CRegisteredTCInfo>* -- STLport 4.6 front end of __partial_sort
// Flags: /Gr
// Leaf: ??$partial_sort@PAU?$pair@VCCharString@@VCRegisteredTCInfo@CTCBase@@@std@@V?$CKeyPairCompareLess@VCCharString@@VCRegisteredTCInfo@CTCBase@@@@@std@@YIXPAU?$pair@VCCharString@@VCRegisteredTCInfo@CTCBase@@@0@00V?$CKeyPairCompareLess@VCCharString@@VCRegisteredTCInfo@CTCBase@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E77B6, 20 bytes, `__fastcall`, `ret 8` (size TU: unaligned entry): first and middle pass through in ecx / edx.
// Type: the only caller is __introsort_loop 0x004E823B of the thing-component registry; the callee is the landed __partial_sort 0x004E6E9E of the
//   same pair and comparator.
// Name: STLport 4.6 _algo.h; a plain std:: instance. Was the shared stand-in ?fn_00594de2@@YGHHH@Z.
// Headers: as the landed callee row, with the shared front end (FABLE_RETAIL_STLP_INTROSORT_LOOP, __partial_sort declared only).
#pragma optimize("s", on)
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE_REGISTRY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_INTROSORT_LOOP
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CTCBase.h"
#include "engine/CVectorMap.h"
typedef std::pair<CCharString, CTCBase::CRegisteredTCInfo> CRegistryPair;
template void std::partial_sort(CRegistryPair*, CRegistryPair*, CRegistryPair*, CKeyPairCompareLess<CCharString, CTCBase::CRegisteredTCInfo>);
