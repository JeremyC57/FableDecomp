// std::_Construct<CHeroLogBook::CQuestDesc, CHeroLogBook::CQuestDesc>(p, value) -- placement copy of one quest entry of the log book
// Leaf: ??$_Construct@VCQuestDesc@CHeroLogBook@@V12@@std@@YIXPAVCQuestDesc@CHeroLogBook@@ABV12@@Z
// Retail: Fable.exe @ 0x0047C250, 47 bytes; __fastcall (ecx = the slot, edx = the value).
// Callees: CCharString::CCharString(const CCharString&) 0x0099EC30 (TextDescription +0x04), vector<CQuestObjectiveDesc> copy constructor 0x0047BA50
//   (QuestSubObjectives +0x0C); ScriptID +0x00 and QuestStatus +0x08 are copied inline (the implicit copy constructor).
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CHEROLOGBOOK_QUEST_DESCS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CHeroLogBook.h"

template void std::_Construct(CHeroLogBook::CQuestDesc*, const CHeroLogBook::CQuestDesc&);
