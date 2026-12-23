// std::_List_base<COpinionTransientOffset, std::allocator<COpinionTransientOffset> >::_List_base(const allocator&) -- STLport 4.6: allocate the head node and link it to itself
// Leaf: ??0?$_List_base@VCOpinionTransientOffset@@V?$allocator@VCOpinionTransientOffset@@@std@@@std@@QAE@ABV?$allocator@VCOpinionTransientOffset@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00450D90, 27 bytes, compiled for size.
// Identity: called by COpinionDeedEffectsDef::COpinionDeedEffectsDef 0x00456D69 (member Effects) and by 0x004792CF; the node is 0x20 bytes (8 + 0x18).
//   Its partner ~_List_base is 0x00450DAB. Was the free function LinkedList_Initialize.
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_SERIALISE
#define FABLE_RETAIL_COPINIONTRANSIENTOFFSET_BINARY
#define FABLE_RETAIL_COPINIONTRANSIENTOFFSET_COPY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
#include "engine/CTCCreatureOpinionOfHero.h"   // COpinionTransientOffset
#pragma optimize("s", on)
template std::_List_base<COpinionTransientOffset, std::allocator<COpinionTransientOffset> >::_List_base(const std::allocator<COpinionTransientOffset>&);
