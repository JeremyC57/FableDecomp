// std::__uninitialized_copy(const CScriptConversation::CConversationLine* first, const CConversationLine* last, CConversationLine* result, const __false_type&)
//   -- copy-construct a range of conversation lines (STLport stl/_uninitialized.h)
// Leaf: ??$__uninitialized_copy@PBVCConversationLine@CScriptConversation@@PAV12@@std@@YIPAVCConversationLine@CScriptConversation@@PBV12@0PAV12@ABU__false_type@0@@Z
// Retail: Fable.exe @ 0x006E68A0, 66 bytes, __fastcall, `ret 8`.
// Name: its caller, the copy constructor of vector<CConversationLine> 0x006E6A30 (landed), binds this spelling.
// Callee: CCharString::CCharString(const CCharString&) @ 0x0099EC30 (LineToSay +0x08).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_SCRIPT_CONVERSATION_UPDATE_PASS31
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CScriptConversation.h"

template CScriptConversation::CConversationLine* __fastcall std::__uninitialized_copy(const CScriptConversation::CConversationLine*,
    const CScriptConversation::CConversationLine*, CScriptConversation::CConversationLine*, const std::__false_type&);
