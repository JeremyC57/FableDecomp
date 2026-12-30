// std::__uninitialized_fill_n<CScriptConversation::CConversationLine*, ..>
// Leaf: ??$__uninitialized_fill_n@PAVCConversationLine@CScriptConversation@@IV12@@std@@YIPAVCConversationLine@CScriptConversation@@PAV12@IABV12@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006E65F0; called by vector<CScriptConversation::CConversationLine>::_M_insert_overflow 0x006E6BC0.
// Name: STLport's own function on the class of the shared header (Ego_r.pdb: class CConversationLine nested in CScriptConversation); no PDB name set lists this instance.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_SCRIPT_CONVERSATION_UPDATE_PASS31
#include "engine/CScriptConversation.h"

template CScriptConversation::CConversationLine* std::__uninitialized_fill_n<CScriptConversation::CConversationLine*, unsigned int, CScriptConversation::CConversationLine>(CScriptConversation::CConversationLine*, unsigned int, const CScriptConversation::CConversationLine&, const std::__false_type&);
