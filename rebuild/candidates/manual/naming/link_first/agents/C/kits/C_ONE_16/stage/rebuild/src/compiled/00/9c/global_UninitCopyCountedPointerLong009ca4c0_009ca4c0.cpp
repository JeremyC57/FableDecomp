// std::__uninitialized_copy(first, last, result, __false_type) for NGameText::CDataBankTextEntry -- STLport 4.6: copy-construct the 8-byte entries
// Leaf: ??$__uninitialized_copy@PAVCDataBankTextEntry@NGameText@@PAV12@@std@@YIPAVCDataBankTextEntry@NGameText@@PAV12@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009CA4C0, 51 bytes.
// Caller: vector::reserve 0x009CB1F0.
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
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#include "fable_string.h"
#include "engine/NGameText_CDataBank.h"
#include "stlport/fable_containers.h"
typedef NGameText::CDataBankTextEntry TEntry;
template TEntry* __fastcall std::__uninitialized_copy<TEntry*, TEntry*>(TEntry*, TEntry*, TEntry*, const std::__false_type&);
