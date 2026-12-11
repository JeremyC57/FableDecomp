// Leaf: ??$__insertion_sort@PAVCCharString@@U?$less@VCCharString@@@std@@@std@@YIXPAVCCharString@@0U?$less@VCCharString@@@0@@Z
// Flags: /Gr
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_INSERTION_SORT_BODY
#include "fable_string.h"
#include "stlport/fable_containers.h"

template void __fastcall std::__insertion_sort(CCharString*,CCharString*,std::less<CCharString>);
