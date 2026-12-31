// Leaf: ??1?$_List_base@VCNavQuadTreeMap@@V?$allocator@VCNavQuadTreeMap@@@std@@@std@@QAE@XZ
// std::_List_base<CNavQuadTreeMap>::~_List_base() -- STLport list base destructor: clear the nodes (_List_base::clear 0x00A17390), then free the sentinel node
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A17510, 25 bytes. The same code stands at 0x00A17570 (~list).
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DBOXI_COPY
#include "engine/CNavQuadTreeMap.h"
#include "stlport/fable_containers.h"

template std::_List_base<CNavQuadTreeMap, std::allocator<CNavQuadTreeMap> >::~_List_base();
