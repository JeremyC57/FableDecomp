// Leaf: ?_M_create_node@?$list@VCWideString@@V?$allocator@VCWideString@@@std@@@std@@IAEPAU?$_List_node@VCWideString@@@2@ABVCWideString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005F80A1.
// Form: as row 0x00578F1A (the same template function), shared headers.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CWIDESTRING
#include "fable_string.h"
#include "stlport/fable_containers.h"
#pragma optimize("s",on)
template std::_List_node<CWideString> * std::list<CWideString, std::allocator<CWideString> >::_M_create_node(CWideString const &);
