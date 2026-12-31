// std::vector<CHeroLogBook::CQuestObjectiveDesc>::push_back(const CHeroLogBook::CQuestObjectiveDesc& x) -- STLport append: copy-construct at the finish when there is room, else grow through _M_insert_overflow
// Retail: Fable.exe (TLC, VC7.1) @ 0x0047C420, 80 bytes, `ret 4`.
// Callees: CCharString::CCharString(const CCharString&) @ 0x0099EC30 (the implicit CQuestObjectiveDesc copy
// constructor, inlined), vector<CQuestObjectiveDesc>::_M_insert_overflow(position, x, const __false_type&, n, atend)
// @ 0x0047C030.
// Shape: STLport 4.x `push_back` as the CQuestDesc instantiation 0x0047CDE0: placement new with its null test,
// `++_M_finish` re-read (`add dword ptr [edi+4],0Ch`), the `__false_type` temporary over the dead `x` slot. The
// element copy is SubObjectiveID (dword), TextDescription (CCharString copy), QuestObjectiveCompleted (byte).
// Speed TU (the CHeroLogBook module).
// Label correction: the catalog's "Vector_PushBack_PersistInfo" is a guess; the 12-byte {dword, CCharString, bool}
// element is Ego_r.pdb CHeroLogBook::CQuestObjectiveDesc, whose landed __uninitialized_copy 0x0047B5F0 documents this
// row as the objective push_back calling _M_insert_overflow 0x0047C030.
// Leaf: ?push_back@?$vector@VCQuestObjectiveDesc@CHeroLogBook@@V?$allocator@VCQuestObjectiveDesc@CHeroLogBook@@@std@@@std@@QAEXABVCQuestObjectiveDesc@CHeroLogBook@@@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_CHEROLOGBOOK_QUEST_DESCS
#include "engine/CHeroLogBook.h"
template void std::vector<CHeroLogBook::CQuestObjectiveDesc>::push_back(const CHeroLogBook::CQuestObjectiveDesc&);
