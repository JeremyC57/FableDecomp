// std::list<COpinionTransientOffset>::push_back(const COpinionTransientOffset&) -- STLport 4.6: insert(end(), x)
// Leaf: ?push_back@?$list@VCOpinionTransientOffset@@V?$allocator@VCOpinionTransientOffset@@@std@@@std@@QAEXABVCOpinionTransientOffset@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00479449, 29 bytes, compiled for size.
// Identity: called by 0x00479369, 0x00682140 (twice) and 0x00682810; insert() is expanded in it and _M_create_node 0x00471C79 is called. Same function
//   as before, now with the two-argument list type.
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
template void std::list<COpinionTransientOffset>::push_back(const COpinionTransientOffset&);
