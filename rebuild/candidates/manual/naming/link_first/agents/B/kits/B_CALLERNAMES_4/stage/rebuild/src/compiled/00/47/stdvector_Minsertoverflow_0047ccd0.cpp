// std::vector::_M_insert_overflow(CQuestDesc* position, const CQuestDesc& x, const __false_type&, unsigned int fillLength, bool atEnd) -- (vector<CHeroLogBook::CQuestDesc>) STLport growth path of the hero log book's quest list: allocate size + max(size, n), copy-construct the head, n copies of x and (unless at the end) the tail, destroy and free the old block
// Leaf: ?_M_insert_overflow@?$vector@VCQuestDesc@CHeroLogBook@@V?$allocator@VCQuestDesc@CHeroLogBook@@@std@@@std@@IAEXPAVCQuestDesc@CHeroLogBook@@ABV34@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0047CCD0, 255 bytes, thiscall `ret 14h` (position, x, the tag, fillLength, atEnd); /O2.
// Identity: stride 24 (signed divide by 24: 0x2AAAAAAB, `sar edx,2`) with the landed out-of-line helpers of this
//   element, __uninitialized_copy 0x0047C290, __uninitialized_fill_n 0x0047C2E0 and __destroy_aux 0x0047C800 (landed as
//   "DestroyAux_SNamedListRecord18"); single caller, the quest push_back 0x0047CE32. The catalog label
//   "Std_Vector_Insert_Range" is wrong: this is _M_insert_overflow.
// Callees: malloc 0x00BFEA0E, __uninitialized_copy 0x0047C290 (head and tail), CCharString(const CCharString&) 0x0099EC30
//   and vector<CQuestObjectiveDesc>(const vector&) 0x0047BA50 (the inlined n == 1 copy), __uninitialized_fill_n 0x0047C2E0,
//   __destroy_aux(first, last, const __false_type&) 0x0047C800, free 0x00BFEA14.
// Shape: STLport 4.x `_M_insert_overflow(.., const __false_type&, ..)` as 0x0047C140 (out-of-line __destroy_aux, every empty
//   tag homed on the live `atEnd` slot through the same-TU helper bodies).
// Model: Ego_r.pdb CHeroLogBook::CQuestDesc {ScriptID, TextDescription, QuestStatus, QuestSubObjectives}, as the landed
//   0x0047C290; CCharString is the engine's one-pointer string handle; STLport's three vector words.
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
template void std::vector<CHeroLogBook::CQuestDesc>::_M_insert_overflow(CHeroLogBook::CQuestDesc*, const CHeroLogBook::CQuestDesc&, const std::__false_type&, size_t, bool);
