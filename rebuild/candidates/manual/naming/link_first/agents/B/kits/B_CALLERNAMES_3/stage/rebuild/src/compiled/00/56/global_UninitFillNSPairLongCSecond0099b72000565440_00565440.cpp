// std::__uninitialized_fill_n over pair<float, CWideString> -- STLport 4.6: construct n copies of the pair (the string through its copy constructor 0x0099B720), return the end
// Leaf: ??$__uninitialized_fill_n@PAU?$pair@MVCWideString@@@std@@IU12@@std@@YIPAU?$pair@MVCWideString@@@0@PAU10@IABU10@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00565440, 50 bytes. Caller: vector<pair<float, CWideString> >::_M_insert_overflow 0x00569450.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "stlport/fable_containers.h"
template std::pair<float, CWideString>* __fastcall std::__uninitialized_fill_n<std::pair<float, CWideString>*, unsigned int, std::pair<float, CWideString> >(std::pair<float, CWideString>*, unsigned int, const std::pair<float, CWideString>&, const std::__false_type&);
