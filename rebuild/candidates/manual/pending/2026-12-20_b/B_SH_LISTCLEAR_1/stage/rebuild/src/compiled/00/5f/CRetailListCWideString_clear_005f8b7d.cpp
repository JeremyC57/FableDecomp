// std::_List_base<CWideString>::clear() -- STLport 4.6 list clear: frees every node, then links the header node to itself
// Leaf: ?clear@?$_List_base@VCWideString@@V?$allocator@VCWideString@@@std@@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005F8B7D. Callers: ~_List_base<CWideString> 0x005F900A.
// Callee: ~CWideString 0x0099B510.
// Form: explicit instantiation of the shared template on the real element type.
#define FABLE_RETAIL_CWIDESTRING
#include "fable_string.h"
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
template void std::_List_base<CWideString, std::allocator<CWideString> >::clear();
