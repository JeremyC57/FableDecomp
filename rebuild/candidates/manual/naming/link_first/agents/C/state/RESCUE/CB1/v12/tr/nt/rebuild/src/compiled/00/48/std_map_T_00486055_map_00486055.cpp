// Leaf: ??0?$map@VCWideString@@_NU?$less@VCWideString@@@std@@V?$allocator@U?$pair@$$CBVCWideString@@_N@std@@@3@@std@@QAE@XZ
#define FABLE_RETAIL_STLP_MAP
#include "fable_string.h"
#include "stlport/fable_map.h"
#pragma optimize("s", on)
template std::map<CWideString, bool, std::less<CWideString>, std::allocator<std::pair<const CWideString, bool> > >::map();
