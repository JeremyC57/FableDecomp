// std::list<COpinionTransientOffset>::erase(iterator, iterator) -- STLport 4.6 (stlport/fable_containers.h), explicit instantiation
// Leaf: ?erase@?$list@VCOpinionTransientOffset@@V?$allocator@VCOpinionTransientOffset@@@std@@@std@@QAE?AU?$_List_iterator@VCOpinionTransientOffset@@U?$_Nonconst_traits@VCOpinionTransientOffset@@@std@@@2@U32@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00471BE9, 48 bytes, `ret 0Ch`; a size-optimised TU.
// Identity: called by the list's operator= 0x00471B73 only, when the source is the shorter one. Callee: free 0x00BFEA14.
// The one-node erase is expanded in the loop (FABLE_RETAIL_STLP_LIST_ERASE_FORCEINLINE): the size TU would call it otherwise.
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_SERIALISE
#define FABLE_RETAIL_COPINIONTRANSIENTOFFSET_BINARY
#define FABLE_RETAIL_COPINIONTRANSIENTOFFSET_COPY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_ERASE_RANGE
#define FABLE_RETAIL_STLP_LIST_ERASE_FORCEINLINE
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/CTCCreatureOpinionOfHero.h"   // COpinionTransientOffset
#pragma optimize("s", on)
typedef std::list<COpinionTransientOffset> TTransientOffsets;
template TTransientOffsets::iterator TTransientOffsets::erase(TTransientOffsets::iterator, TTransientOffsets::iterator);
