// std::_List_base<std::pair<CWideString, long> >::clear() -- STLport 4.6 _list.c
// Leaf: ?clear@?$_List_base@U?$pair@VCWideString@@J@std@@V?$allocator@U?$pair@VCWideString@@J@std@@@2@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005D8517; size-optimised TU.
// Identity: its only caller is ~_List_base<pair<CWideString, long> > 0x005D864B; it destroys a CWideString at node +8 and frees each node.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CWIDESTRING
#include "fable_string.h"
#include "stlport/fable_containers.h"
#pragma optimize("s", on)

template void std::_List_base<std::pair<CWideString, long>, std::allocator<std::pair<CWideString, long> > >::clear();
