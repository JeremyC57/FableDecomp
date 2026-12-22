// std::__copy<CHeroLogBook::CQuestDesc*, CHeroLogBook::CQuestDesc*, int>(first, last, result, random_access_iterator_tag, int*) -- element assignment over a counted range
// Leaf: ??$__copy@PAVCQuestDesc@CHeroLogBook@@PAV12@H@std@@YIPAVCQuestDesc@CHeroLogBook@@PAV12@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0047C600, __fastcall, `ret 0Ch`.
// Name: STLport 4.6 __copy, random-access form; the spelling its caller CHeroLogBook::Clear 0x0047AE50 binds. The 24-byte element assigns a word, a
//   CCharString (0x0099EFB0), a word and the objective vector (vector<CQuestObjectiveDesc>::operator= 0x0047BE50).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CHEROLOGBOOK_QUEST_DESCS
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#include "engine/CHeroLogBook.h"

template CHeroLogBook::CQuestDesc* __fastcall std::__copy(CHeroLogBook::CQuestDesc*, CHeroLogBook::CQuestDesc*, CHeroLogBook::CQuestDesc*, const std::random_access_iterator_tag&, int*);
