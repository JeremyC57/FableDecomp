// std::vector<NGameText::CTextTag >::_M_insert_overflow -- STLport 4.6: grow to size + max(size, n), copy both halves and construct the new elements between them
// Leaf: ?_M_insert_overflow@?$vector@VCTextTag@NGameText@@V?$allocator@VCTextTag@NGameText@@@std@@@std@@IAEXPAVCTextTag@NGameText@@ABV34@ABU__false_type@2@I_N@Z
// Flags: /Gr
// Layout: vector3 pointers; pair stride8 and CCharString at+4 from ctor99ec30 indexed access.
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
template void std::vector<NGameText::CTextTag >::_M_insert_overflow(NGameText::CTextTag*, const NGameText::CTextTag&, const std::__false_type&, unsigned int, bool);
