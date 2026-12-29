// NGameText::CDataBank::CloseTextAndGroups() -- empty the entry table and the text and group entry buffers (STLport erase(begin(), end()) on each: move the empty tail down, destroy the rest, rewrite the last pointer)
// Leaf: ?CloseTextAndGroups@CDataBank@NGameText@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009C8660, 154 bytes (+6 int3 padding), plain `ret`.
// Name: FableWin.pdb ?CloseTextAndGroups@CDataBank@NGameText@@IAEXXZ (protected, non-virtual). The catalog label
// "CommitChanges" is not the name; the only callers are CDataBank::Close 0x009C8BF0 (`CloseTextAndGroups(); CBankFile::Close();`)
// and 0x009C87DA.
// Callees: memmove @ 0x00BFEAE6 (Entries holds plain pointers), `__fastcall __copy(first, last, result, const random_access_iterator_tag&, int*)`
// @ 0x009CA660 / 0x009CA6C0 and `__fastcall std::__destroy_aux(first, last, const __false_type&)` @ 0x009CABC0 / 0x009CAC00 for the
// entries of TextEntryBuffer (8 bytes each) and GroupEntryBuffer (4 bytes each).
// Layout: Entries +0x1E0, TextEntryBuffer +0x1EC, GroupEntryBuffer +0x1F8 (CArrays of 12 bytes; see the ctor 0x009C85A0).
// Shape: clear() is STLport's erase(begin(), end()); all three are expanded here. The two empty tags of a call share the high byte of the
// one frame slot. The four STLport functions are only declared, because Fable.exe calls them.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE_TOUCHRESOURCE
#define FABLE_RETAIL_CMESHDATABANK_NOTIFY_ENTRY
#define FABLE_RETAIL_C3DANIMATIONINFO_BUILD
#define FABLE_RETAIL_CRESOURCELIST_MAKEFREESPACE
#define FABLE_RETAIL_NGAMETEXT_DATABANK_GROUPTEXT
#define FABLE_RETAIL_NGAMETEXT_GETPGROUPENTRY
#define FABLE_RETAIL_NGAMETEXT_CDATABANK_NOTIFYENTRYADDED
#define FABLE_RETAIL_VT_NGAMETEXT_CDATABANK
#define FABLE_RETAIL_CBANKFILE_CTOR_DECL
#define FABLE_RETAIL_WORLD_LEVEL_WAD_PASS33
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#include "fable_string.h"
#include "engine/NGameText_CDataBank.h"
namespace std {
template<> NGameText::CDataBankTextEntry* __fastcall __copy(NGameText::CDataBankTextEntry*, NGameText::CDataBankTextEntry*, NGameText::CDataBankTextEntry*, const random_access_iterator_tag&, int*);
template<> NGameText::CDataBankGroupEntry* __fastcall __copy(NGameText::CDataBankGroupEntry*, NGameText::CDataBankGroupEntry*, NGameText::CDataBankGroupEntry*, const random_access_iterator_tag&, int*);
template<> void __fastcall __destroy_aux<NGameText::CDataBankTextEntry*>(NGameText::CDataBankTextEntry* first, NGameText::CDataBankTextEntry* last, const __false_type&);
template<> void __fastcall __destroy_aux<NGameText::CDataBankGroupEntry*>(NGameText::CDataBankGroupEntry* first, NGameText::CDataBankGroupEntry* last, const __false_type&);
}
namespace NGameText {
void CDataBank::CloseTextAndGroups()
{
    Entries.clear();
    TextEntryBuffer.clear();
    GroupEntryBuffer.clear();
}
}
