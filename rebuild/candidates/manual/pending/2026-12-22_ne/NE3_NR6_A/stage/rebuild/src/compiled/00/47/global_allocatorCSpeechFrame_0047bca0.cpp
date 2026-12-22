// std::_Destroy<CHeroLogBook::CQuestObjectiveDesc*>(first, last) -- run the element destructor over the range
// Leaf: ??$_Destroy@PAVCQuestObjectiveDesc@CHeroLogBook@@@std@@YIXPAVCQuestObjectiveDesc@CHeroLogBook@@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0047BCA0, /O2.
// Name: STLport 4.6 _construct.h; its only caller is vector<CQuestObjectiveDesc>::operator= 0x0047BE50, _Destroy(__copy(...), _M_finish).
//   The element is 12 bytes with a CCharString at +4 (Ego_r.pdb CHeroLogBook::CQuestObjectiveDesc: unsigned long, CCharString, bool).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CHEROLOGBOOK_QUEST_DESCS
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE_FASTCALL
#include "engine/CHeroLogBook.h"

template void __fastcall std::_Destroy(CHeroLogBook::CQuestObjectiveDesc*, CHeroLogBook::CQuestObjectiveDesc*);
