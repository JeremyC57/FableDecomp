// std::list<COpinionTransientOffset>::_M_insert_dispatch<const_iterator>(iterator position, const_iterator first, const_iterator last, const __false_type&) -- STLport 4.6: insert a copy of each element of the range
// Leaf: ??$_M_insert_dispatch@U?$_List_iterator@VCOpinionTransientOffset@@U?$_Const_traits@VCOpinionTransientOffset@@@std@@@std@@@?$list@VCOpinionTransientOffset@@V?$allocator@VCOpinionTransientOffset@@@std@@@std@@QAEXU?$_List_iterator@VCOpinionTransientOffset@@U?$_Nonconst_traits@VCOpinionTransientOffset@@@std@@@1@U?$_List_iterator@VCOpinionTransientOffset@@U?$_Const_traits@VCOpinionTransientOffset@@@std@@@1@1ABU__false_type@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00471C40, 57 bytes, compiled for size.
// Identity: called by the range insert 0x00471C19 only, from list::operator= 0x00471B73; it calls _M_create_node 0x00471C79. Same function as before,
//   now with the two-argument list type and STLport's iterator traits.
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_SERIALISE
#define FABLE_RETAIL_COPINIONTRANSIENTOFFSET_BINARY
#define FABLE_RETAIL_COPINIONTRANSIENTOFFSET_COPY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_BUY_FROM_SELLER_LIST_INSERT_PASS30
#define FABLE_RETAIL_STLP_LIST_CREATE_NODE_NOINLINE
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/CTCCreatureOpinionOfHero.h"   // COpinionTransientOffset
#pragma optimize("s", on)
typedef std::list<COpinionTransientOffset> TTransientOffsets;
template void TTransientOffsets::_M_insert_dispatch<TTransientOffsets::const_iterator>(TTransientOffsets::iterator, TTransientOffsets::const_iterator, TTransientOffsets::const_iterator, const std::__false_type&);
