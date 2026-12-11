// Leaf: ??$__introsort_loop@PAVCCharString@@V1@HU?$less@VCCharString@@@std@@@std@@YIXPAVCCharString@@00HU?$less@VCCharString@@@0@@Z
// Flags: /Gr
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_INTROSORT_LOOP
#define FABLE_RETAIL_STLP_MEDIAN_DECL_PASS32
#include "fable_string.h"
#include "stlport/fable_containers.h"

template void __fastcall std::__introsort_loop(CCharString*,CCharString*,CCharString*,int,std::less<CCharString>);
