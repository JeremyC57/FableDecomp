// NGameText::CDataBank::~CDataBank() -- empties the text and group tables, then the members and the two base classes go
// Leaf: ??1CDataBank@NGameText@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009C87C0, 202 bytes; stores the class tables 0x0129B4D4 and 0x0129B528.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CloseTextAndGroups 0x009C8660, ~CCharString 0x0099EAE0, __destroy_aux 0x009CAC00 (groups) and 0x009CABC0 (texts), free 0x00BFEA14, ~CResourceBank 0x009FC690,
//   ~CBankFileAsync 0x009D6490.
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

// The two range destroys are rows of their own (0x009CABC0, 0x009CAC00): declared, so that they stay calls as in retail.
namespace std {
template<> void __fastcall __destroy_aux<NGameText::CDataBankTextEntry*>(NGameText::CDataBankTextEntry* first, NGameText::CDataBankTextEntry* last, const __false_type&);
template<> void __fastcall __destroy_aux<NGameText::CDataBankGroupEntry*>(NGameText::CDataBankGroupEntry* first, NGameText::CDataBankGroupEntry* last, const __false_type&);
}

namespace NGameText {
CDataBank::~CDataBank()
{
    CloseTextAndGroups();
}
}
