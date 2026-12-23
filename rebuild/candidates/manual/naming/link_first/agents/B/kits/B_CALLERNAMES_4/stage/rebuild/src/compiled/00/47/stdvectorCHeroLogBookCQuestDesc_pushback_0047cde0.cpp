// std::vector<CHeroLogBook::CQuestDesc>::push_back(const CHeroLogBook::CQuestDesc& x) -- STLport append: copy-construct at the finish when there is room, else grow through _M_insert_overflow
// Retail: Fable.exe (TLC, VC7.1) @ 0x0047CDE0, 96 bytes (+ int3 padding), `ret 4`.
// Callees: CCharString::CCharString(const CCharString&) @ 0x0099EC30 and std::vector<CQuestObjectiveDesc>::vector(const
// vector&) @ 0x0047BA50 (the implicit CQuestDesc copy constructor, inlined), vector<CQuestDesc>::_M_insert_overflow(
// position, x, const __false_type&, n, atend) @ 0x0047CCD0.
// Shape: STLport 4.x `push_back(x) { if (_M_finish != _M_end_of_storage._M_data) { _Construct(_M_finish, x);
// ++_M_finish; } else _M_insert_overflow(_M_finish, x, _IsPODType(), 1UL, true); }` -- placement new keeps the null
// test, `++_M_finish` re-reads the member (`add dword ptr [edi+4],18h`), the `__false_type` temporary is homed in
// the dead `x` argument slot (`lea eax,[esp+14h]`). Speed TU (the CHeroLogBook module, as the landed 0x0047C290).
// Label correction: the catalog's "Vector_PushBack_DialogueNarrative" is a guess; the 24-byte element built by
// ScriptID / CCharString 0x0099EC30 / QuestStatus / vector copy 0x0047BA50 is CHeroLogBook::CQuestDesc (see the
// landed __uninitialized_copy 0x0047C290 and __uninitialized_fill_n 0x0047C2E0 of the same vector). Caller 0x0047AF1C
// (CHeroLogBook).
// Leaf: ?push_back@?$vector@VCQuestDesc@CHeroLogBook@@V?$allocator@VCQuestDesc@CHeroLogBook@@@std@@@std@@QAEXABVCQuestDesc@CHeroLogBook@@@Z
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY         // 0x0047BA50
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY     // 0x0047CCD0
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CHEROLOGBOOK_QUEST_DESCS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CHeroLogBook.h"
template void std::vector<CHeroLogBook::CQuestDesc>::push_back(const CHeroLogBook::CQuestDesc&);
