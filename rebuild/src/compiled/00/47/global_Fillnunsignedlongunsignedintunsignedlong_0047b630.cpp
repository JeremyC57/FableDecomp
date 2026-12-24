// std::__uninitialized_fill_n(CHeroLogBook::CQuestObjectiveDesc* first, unsigned int n, const CHeroLogBook::CQuestObjectiveDesc& x, const __false_type&)
//   -- copy-construct n quest objectives (STLport stl/_uninitialized.h)
// Leaf: ??$__uninitialized_fill_n@PAVCQuestObjectiveDesc@CHeroLogBook@@IV12@@std@@YIPAVCQuestObjectiveDesc@CHeroLogBook@@PAV12@IABV12@ABU__false_type@0@@Z
// Retail: Fable.exe @ 0x0047B630, 56 bytes, __fastcall, `ret 8`.
// Name: its only caller, vector<CQuestObjectiveDesc>::_M_insert_overflow 0x0047C030 (landed; call at 0x0047C0D8), binds this spelling.
// Callee: CCharString::CCharString(const CCharString&) @ 0x0099EC30 (TextDescription +0x04).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CHEROLOGBOOK_QUEST_DESCS
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CHeroLogBook.h"

template CHeroLogBook::CQuestObjectiveDesc* __fastcall std::__uninitialized_fill_n(CHeroLogBook::CQuestObjectiveDesc*, unsigned int,
    const CHeroLogBook::CQuestObjectiveDesc&, const std::__false_type&);
