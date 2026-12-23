// std::__uninitialized_copy over pair<float, CWideString> -- STLport 4.6: copy-construct [first, last) into raw storage (the string through its copy constructor 0x0099B720), return the end
// Leaf: ??$__uninitialized_copy@PAU?$pair@MVCWideString@@@std@@PAU12@@std@@YIPAU?$pair@MVCWideString@@@0@PAU10@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00565400, 54 bytes. Callers: vector<pair<float, CWideString> >::_M_insert_overflow 0x00569450 and its units.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "stlport/fable_containers.h"
template std::pair<float, CWideString>* __fastcall std::__uninitialized_copy<std::pair<float, CWideString>*, std::pair<float, CWideString>*>(std::pair<float, CWideString>*, std::pair<float, CWideString>*, std::pair<float, CWideString>*, const std::__false_type&);
