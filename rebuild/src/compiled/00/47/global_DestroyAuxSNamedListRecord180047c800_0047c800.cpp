// std::__destroy_aux for CHeroLogBook::CQuestDesc -- STLport 4.6
// Leaf: ??$__destroy_aux@PAVCQuestDesc@CHeroLogBook@@@std@@YIXPAVCQuestDesc@CHeroLogBook@@0ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0047C800, length 85 bytes.
// Callees: ~CCharString @ 0x0099EAE0, free @ 0x00BFEA14.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CHEROLOGBOOK_QUEST_DESCS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CHeroLogBook.h"
template void __fastcall std::__destroy_aux<CHeroLogBook::CQuestDesc*>(CHeroLogBook::CQuestDesc*, CHeroLogBook::CQuestDesc*, const std::__false_type&);
