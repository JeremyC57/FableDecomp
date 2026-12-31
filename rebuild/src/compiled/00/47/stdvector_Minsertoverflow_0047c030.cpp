// std::vector::_M_insert_overflow(CQuestObjectiveDesc* position, const CQuestObjectiveDesc& x, const __false_type&, unsigned int fillLength, bool atEnd) -- (vector<CHeroLogBook::CQuestObjectiveDesc>) STLport growth path of the hero log book's objective list: allocate size + max(size, n), copy-construct the head, n copies of x and (unless at the end) the tail, destroy and free the old block
// Leaf: ?_M_insert_overflow@?$vector@VCQuestObjectiveDesc@CHeroLogBook@@V?$allocator@VCQuestObjectiveDesc@CHeroLogBook@@@std@@@std@@IAEXPAVCQuestObjectiveDesc@CHeroLogBook@@ABV34@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0047C030, 270 bytes, thiscall `ret 14h` (position, x, the tag, fillLength, atEnd); /O2.
// Identity: stride 12 (signed divide by 12: 0x2AAAAAAB, `sar edx,1`) with the landed out-of-line helpers of this element,
//   __uninitialized_copy 0x0047B5F0 and __uninitialized_fill_n 0x0047B630; callers are the objective push_back 0x0047C466
//   and the add-objective code 0x0047A9D6. The catalog label "Vector_ExpandWithFill_Complex" is behavioural.
// Form: as row 0x0047CCD0 (the same template function, other types), shared headers.
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY         // 0x0047BA50
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY                // 0x0047C290
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N              // 0x0047C2E0
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL          // 0x0047C800
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CHEROLOGBOOK_QUEST_DESCS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CHeroLogBook.h"
template void std::vector<CHeroLogBook::CQuestObjectiveDesc>::_M_insert_overflow(CHeroLogBook::CQuestObjectiveDesc*, const CHeroLogBook::CQuestObjectiveDesc&, const std::__false_type&, size_t, bool);
