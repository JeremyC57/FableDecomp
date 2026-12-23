// std::list<COpinionTransientOffset>::insert(iterator, const_iterator, const_iterator) -- STLport 4.6 (stlport/fable_containers.h), explicit instantiation
// Leaf: ??$insert@U?$_List_iterator@VCOpinionTransientOffset@@U?$_Const_traits@VCOpinionTransientOffset@@@std@@@std@@@?$list@VCOpinionTransientOffset@@V?$allocator@VCOpinionTransientOffset@@@std@@@std@@QAEXU?$_List_iterator@VCOpinionTransientOffset@@U?$_Nonconst_traits@VCOpinionTransientOffset@@@std@@@1@U?$_List_iterator@VCOpinionTransientOffset@@U?$_Const_traits@VCOpinionTransientOffset@@@std@@@1@1@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00471C19, 39 bytes, `ret 0Ch`; a size-optimised TU.
// Identity: called by the list's operator= 0x00471B73 only, when the source is the longer one. It passes a zeroed __false_type to
//   _M_insert_dispatch 0x00471C40.
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_SERIALISE
#define FABLE_RETAIL_COPINIONTRANSIENTOFFSET_BINARY
#define FABLE_RETAIL_COPINIONTRANSIENTOFFSET_COPY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_INSERT_DISPATCH_DECL_PASS33
#define FABLE_RETAIL_STLP_FALSE_TAG_POD
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/CTCCreatureOpinionOfHero.h"   // COpinionTransientOffset
#pragma optimize("s", on)
typedef std::list<COpinionTransientOffset> TTransientOffsets;
template void TTransientOffsets::insert<TTransientOffsets::const_iterator>(TTransientOffsets::iterator, TTransientOffsets::const_iterator, TTransientOffsets::const_iterator);
