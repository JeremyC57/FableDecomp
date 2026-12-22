// std::vector<NGameText::CDataBankGroupEntry >::push_back -- STLport 4.6: append x, growing through _M_insert_overflow when full
// Leaf: ?push_back@?$vector@VCDataBankGroupEntry@NGameText@@V?$allocator@VCDataBankGroupEntry@NGameText@@@std@@@std@@QAEXABVCDataBankGroupEntry@NGameText@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009CB790, 57 bytes (+ int3 padding), thiscall `ret 4`.
// Identity: called once by the NGameText::CDataBank virtual at 0x009C8C00 on `lea ecx,[ebx+...]` = CDataBank::GroupEntryBuffer (retail +0x1F8),
//   Ego_r.pdb CArray<NGameText::CDataBankGroupEntry> (retail CArray = the 12-byte STLport vector). The catalog label is descriptive.
// Callee: _M_insert_overflow(pos, x, __false_type, 1, true) @ 0x009CB5C0 (the __false_type tag lives in x's dead argument
//   slot: `lea edx,[esp+0Ch]` after the two constant pushes).
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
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
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#include "fable_string.h"
#include "engine/NGameText_CDataBank.h"
#include "stlport/fable_containers.h"
template void std::vector<NGameText::CDataBankGroupEntry >::push_back(const NGameText::CDataBankGroupEntry&);
