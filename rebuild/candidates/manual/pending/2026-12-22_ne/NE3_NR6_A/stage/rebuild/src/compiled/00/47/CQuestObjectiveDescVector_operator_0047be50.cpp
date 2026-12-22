// std::vector<CHeroLogBook::CQuestObjectiveDesc>::operator=(const vector& x) -- STLport 4.6 _vector.c
// Leaf: ??4?$vector@VCQuestObjectiveDesc@CHeroLogBook@@V?$allocator@VCQuestObjectiveDesc@CHeroLogBook@@@std@@@std@@QAEAAV01@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0047BE50, /O2.
// Identity: calls the vector's proven _M_clear 0x0047BD70 and __uninitialized_copy<const CQuestObjectiveDesc*> 0x0047B830; 12-byte elements.
// Callees: malloc 0x00BFEA0E, __uninitialized_copy 0x0047B830, __copy 0x0047B8E0, _Destroy 0x0047BCA0, _M_clear 0x0047BD70.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CHEROLOGBOOK_QUEST_DESCS
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_STLP_UNINIT_FALSE_FASTCALL_DECL
#define FABLE_RETAIL_STLP_DESTROY_RANGE_FASTCALL_DECL
#include "engine/CHeroLogBook.h"

template std::vector<CHeroLogBook::CQuestObjectiveDesc>& std::vector<CHeroLogBook::CQuestObjectiveDesc>::operator=(const std::vector<CHeroLogBook::CQuestObjectiveDesc>&);
