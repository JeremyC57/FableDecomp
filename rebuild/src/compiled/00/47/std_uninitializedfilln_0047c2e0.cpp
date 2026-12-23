// std::__uninitialized_fill_n(CHeroLogBook::CQuestDesc* first, unsigned int n, const CHeroLogBook::CQuestDesc& x, const __false_type&) -- copy-construct n quest descriptions from x into raw storage, return the end
// Retail: Fable.exe (TLC, VC7.1) @ 0x0047C2E0, 68 bytes, `ret 8`.
// Callees: CCharString::CCharString(const CCharString&) @ 0x0099EC30, std::vector<CQuestObjectiveDesc>::vector(const
// vector&) @ 0x0047BA50 (both through the implicit CQuestDesc copy constructor).
// Shape: STLport 4.x `__uninitialized_fill_n(first, n, x, const __false_type&)`: `for (; __n > 0; --__n, ++__cur)
// _Construct(&*__cur, __x);` -- `__fastcall` /Gr algorithm (first in ecx, the unsigned count in edx, x and the tag
// on the stack); placement new gives the null test, the element copy is the implicit memberwise copy constructor
// (ScriptID dword, the CCharString copy, QuestStatus dword, the vector copy). Speed TU (`nop` loop-head pad), the
// count rotated into `dec ebx ; jne`.
// Label correction: the catalog's "_Fill_n<unsigned_long*,unsigned_int,unsigned_long>" is propagated; the element is
// Ego_r.pdb CHeroLogBook::CQuestDesc (24 bytes in retail with the 12-byte STLport vector), as the landed sibling
// __uninitialized_copy 0x0047C290; the caller 0x0047CD79 is the vector<CQuestDesc>::_M_insert_overflow 0x0047CCD0.
// Leaf: ??$__uninitialized_fill_n@PAVCQuestDesc@CHeroLogBook@@IV12@@std@@YIPAVCQuestDesc@CHeroLogBook@@PAV12@IABV12@ABU__false_type@0@@Z
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY         // 0x0047BA50
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CHEROLOGBOOK_QUEST_DESCS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CHeroLogBook.h"
template CHeroLogBook::CQuestDesc* __fastcall std::__uninitialized_fill_n<CHeroLogBook::CQuestDesc*, unsigned int, CHeroLogBook::CQuestDesc>(CHeroLogBook::CQuestDesc*, unsigned int, const CHeroLogBook::CQuestDesc&, const std::__false_type&);
