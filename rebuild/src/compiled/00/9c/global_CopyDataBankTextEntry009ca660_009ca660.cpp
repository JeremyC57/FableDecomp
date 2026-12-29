// NGameText::CDataBankTextEntry* __fastcall std::__copy<CDataBankTextEntry*, CDataBankTextEntry*, int>(first, last, result, const random_access_iterator_tag&, int*) -- STLport 4.6 _algobase.h: assign [first, last) over result
// Leaf: ??$__copy@PAVCDataBankTextEntry@NGameText@@PAV12@H@std@@YIPAVCDataBankTextEntry@NGameText@@PAV12@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009CA660, 88 bytes, `ret 0Ch`.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_NGAMETEXT_DATABANK_GROUPTEXT
#include "stlport/fable_containers.h"
#include "engine/NGameText_CDataBank.h"
template NGameText::CDataBankTextEntry* __fastcall std::__copy<NGameText::CDataBankTextEntry*, NGameText::CDataBankTextEntry*, int>(NGameText::CDataBankTextEntry*, NGameText::CDataBankTextEntry*, NGameText::CDataBankTextEntry*, const std::random_access_iterator_tag&, int*);
