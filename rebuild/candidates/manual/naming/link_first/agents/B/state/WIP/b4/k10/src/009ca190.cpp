// std::__uninitialized_copy for NGameText::CTextTag -- STLport 4.6: copy-construct [first, last) into raw storage at result and return the end
// Leaf: ??$__uninitialized_copy@PAVCTextTag@NGameText@@PAV12@@std@@YIPAVCTextTag@NGameText@@PAV12@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009ca190, 54 bytes, __fastcall (first in ecx, last in edx, result + tag on the stack), `ret 8`.
// Identity (probable): callers the _M_insert_overflow 0x009CAD20 and the fill insert 0x009CAF60 that the landed std::vector<NGameText::CTextTag>::resize(n) 0x009CB7D0 (Ego_r.pdb ?resize@?$vector@VCTextTag@NGameText@@...; CTextEntry::Tags) calls; Ego_r.pdb NGameText::CTextTag {long Pos; CCharString Name}; bound only as a FableVector stand-in pair<int, CCharString>.
// Callees: CCharString::CCharString(const CCharString&) 0x0099EC30 (bound).
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STRING_MEMTRACKING_PASS26
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCE_SETRESOURCESIZE
#define FABLE_RETAIL_NGAMETEXT_GETPTEXTENTRY
#define FABLE_RETAIL_NGAMETEXT_DATABANK_GROUPTEXT
#define FABLE_RETAIL_NGAMETEXT_TEXTENTRY_READ_PASS26
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_VECTOR_CHAIN_PASS22
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "fable_string.h"
#include "engine/NGameText_CDataBank.h"
#include "stlport/fable_containers.h"
template NGameText::CTextTag* __fastcall std::__uninitialized_copy(NGameText::CTextTag*, NGameText::CTextTag*, NGameText::CTextTag*, const std::__false_type&);
