// std::list<COpinionTransientOffset>::_M_create_node(const COpinionTransientOffset&) -- STLport 4.6: allocate a 0x20-byte node and copy-construct its value
// Leaf: ?_M_create_node@?$list@VCOpinionTransientOffset@@V?$allocator@VCOpinionTransientOffset@@@std@@@std@@IAEPAU?$_List_node@VCOpinionTransientOffset@@@2@ABVCOpinionTransientOffset@@@Z
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_SERIALISE
#define FABLE_RETAIL_COPINIONTRANSIENTOFFSET_BINARY
#define FABLE_RETAIL_COPINIONTRANSIENTOFFSET_COPY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
#include "engine/CTCCreatureOpinionOfHero.h"   // COpinionTransientOffset
#pragma optimize("s", on)
template std::_List_node<COpinionTransientOffset>* std::list<COpinionTransientOffset>::_M_create_node(const COpinionTransientOffset&);
