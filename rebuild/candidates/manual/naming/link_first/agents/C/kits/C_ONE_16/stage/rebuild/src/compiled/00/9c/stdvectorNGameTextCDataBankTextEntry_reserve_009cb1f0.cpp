// std::vector<NGameText::CDataBankTextEntry>::reserve(size_type) -- STLport 4.6: a bigger block, the entries copied, the old ones destroyed
// Leaf: ?reserve@?$vector@VCDataBankTextEntry@NGameText@@V?$allocator@VCDataBankTextEntry@NGameText@@@std@@@std@@QAEXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009CB1F0, 305 bytes.
// Callees: __uninitialized_copy 0x009CA4C0, malloc 0x00BFEA0E, free 0x00BFEA14.
#define FABLE_RETAIL_STLP_VECTOR_RESERVE
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_STLP_VECTOR_RESERVE_ALLOCATE_AND_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_NGAMETEXT_DATABANK_GROUPTEXT
#define FABLE_RETAIL_NGAMETEXT_GETPGROUPENTRY
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CRESOURCE_TOUCHRESOURCE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCELIST_MAKEFREESPACE
#define FABLE_RETAIL_STLP_VECTOR
#include "fable_string.h"
#include "engine/NGameText_CDataBank.h"
#include "stlport/fable_containers.h"
typedef NGameText::CDataBankTextEntry TEntry;
template void std::vector<TEntry>::reserve(size_t);
