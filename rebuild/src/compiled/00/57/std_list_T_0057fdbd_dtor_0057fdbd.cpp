// std::list<T_0057fdbd>::~list() -- STLport list destructor: clear the nodes (out-of-line _List_base::clear @ 0x0057F58E) then free the sentinel node
// Leaf: ??1?$_List_base@VCHeroMarriageInfo@@V?$allocator@VCHeroMarriageInfo@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0057FDBD, 23 bytes.
// Form: as row 0x00450DAB (the same template function, other types), shared headers.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "stlport/fable_containers.h"
class CHeroMarriageInfo;
template std::_List_base<CHeroMarriageInfo, std::allocator<CHeroMarriageInfo> >::~_List_base();
