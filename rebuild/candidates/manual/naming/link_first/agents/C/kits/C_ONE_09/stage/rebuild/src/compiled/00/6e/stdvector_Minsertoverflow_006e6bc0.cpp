// std::vector::_M_insert_overflow(CConversationLine* position, const CConversationLine& x, const __false_type&, unsigned int fill_len, bool atend) -- STLport non-POD regrowth of a conversation-line vector: allocate old + max(old, n), copy the head, construct the n new copies, copy the tail, destroy and free the old block
// Leaf: ?_M_insert_overflow@?$vector@VCConversationLine@CScriptConversation@@V?$allocator@VCConversationLine@CScriptConversation@@@std@@@std@@IAEXPAVCConversationLine@CScriptConversation@@ABV34@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006E6BC0, 259 bytes, thiscall, `ret 14h`, no EH frame.
// Identity: the catalog's "PairVector_Resize_0x10_elements" is a descriptive auto label. The element is CConversationLine
//   (Ego_r.pdb, 16 bytes: PersonSpeaking +0, PersonSpokenTo +4, LineToSay CCharString +8, ShowSubtitle bool +0xC), named by
//   the landed __uninitialized_copy 0x006E65A0 and __uninitialized_fill_n 0x006E65F0 this body calls; the only caller is
//   the vector's _M_fill_insert (call 0x006E6D7C).
// Callees: malloc 0x00BFEA0E, __uninitialized_copy(.., const __false_type&) 0x006E65A0 (twice), CCharString copy ctor
//   0x0099EC30 (the fill_len == 1 _Construct, implicit line copy inlined), __uninitialized_fill_n(.., const __false_type&)
//   0x006E65F0, ~CCharString 0x0099EAE0 (the inlined _Destroy loop of _M_clear), free 0x00BFEA14.
// Shape: STLport 4.6 verbatim (the landed 0x006182F0 mini-map-marker model): const-reference `(max)`, allocate =
//   `n ? malloc(n * 16) : 0` homed in the dead fill_len slot, _M_clear = inlined _Destroy loop (the end pointer spilled
//   to the atend slot) + `if (_M_start) free(_M_start)`. Every `__false_type()` temporary is homed in the atend argument
//   slot although atend is read later (the empty tag is never written): the two tag-taking helpers are same-TU noinline
//   bodies (auto_inline off).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_SCRIPT_CONVERSATION_UPDATE_PASS31
#include "engine/CScriptConversation.h"
typedef CScriptConversation::CConversationLine TLine;
template void std::vector<TLine>::_M_insert_overflow(TLine*, const TLine&, const std::__false_type&, unsigned int, bool);
