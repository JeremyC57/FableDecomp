// std::vector<std::pair<float, CWideString> >::_M_insert_overflow -- STLport 4.6 growth path
// Leaf: ?_M_insert_overflow@?$vector@U?$pair@MVCWideString@@@std@@V?$allocator@U?$pair@MVCWideString@@@std@@@2@@std@@IAEXPAU?$pair@MVCWideString@@@2@ABU32@ABU__false_type@2@I_N@Z
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00569450. Callees: __uninitialized_copy 0x00565400, __uninitialized_fill_n 0x00565440.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "stlport/fable_containers.h"
template void std::vector<std::pair<float, CWideString> >::_M_insert_overflow(std::pair<float, CWideString>*, const std::pair<float, CWideString>&, const std::__false_type&, unsigned int, bool);
