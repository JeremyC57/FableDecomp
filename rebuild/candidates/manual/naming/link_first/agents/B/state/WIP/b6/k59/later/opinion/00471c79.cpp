// std::list<COpinionTransientOffset>::_M_create_node(const COpinionTransientOffset&) -- STLport 4.6: allocate a 0x20-byte node and copy-construct its value
// Leaf: ?_M_create_node@?$list@VCOpinionTransientOffset@@V?$allocator@VCOpinionTransientOffset@@@std@@@std@@IAEPAU?$_List_node@VCOpinionTransientOffset@@@2@ABVCOpinionTransientOffset@@@Z
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
#include "engine/COpinionTransientOffset.h"
#pragma optimize("s", on)
template std::_List_node<COpinionTransientOffset>* std::list<COpinionTransientOffset>::_M_create_node(const COpinionTransientOffset&);
