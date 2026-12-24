// NGameText::CDataBankTextEntry::BeginLoading(unsigned long, CDataBank&) const -- start the asynchronous read of a text entry and hand its resource to the bank
// Leaf: ?BeginLoading@CDataBankTextEntry@NGameText@@ABEXKAAVCDataBank@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009C8340, 296 bytes, thiscall, `ret 8`.
// Name fix (PLAN3 S2_SIG1): the PDB signature, Ego_r + FableWin.
// Callees: CBankFileAsync::GetAsyncEntry 0x009D58D0, CBankFile::GetEntryDataSize 0x009CC240, CBankFileAsyncEntry::BeginReadDataAutoAlloc 0x009D6100,
//   CTextEntry::CTextEntry 0x009C8250, CResourceBank::AddResource 0x009FC380, CResourceList::MakeFreeSpace 0x009FC4F0, CResource::ListRemove 0x009FBFB0,
//   CResource::ListInsert 0x009FBF90 (TouchResource, expanded).
// Model: the text entry's twin of 0x009C80F0 CDataBankGroupEntry::BeginLoading, on the same shared headers.
//   gDataBankReadPriority (0x01396314) is the landed descriptive name (no PDB data symbol found), typed EThreadedFilePriority.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_NGAMETEXT_DATABANK_GROUPTEXT
#define FABLE_RETAIL_NGAMETEXT_GETPGROUPENTRY
#define FABLE_RETAIL_NGAMETEXT_GETPTEXTENTRY
#define FABLE_RETAIL_TALK_TEXT_ENTRY_VIRTUALS_PASS32
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CRESOURCE_TOUCHRESOURCE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCELIST_MAKEFREESPACE
#define FABLE_RETAIL_C3DANIMATIONINFO_BUILD
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_CBANKFILEASYNC_GETASYNCENTRY
#define FABLE_RETAIL_CBANKFILE_ENTRYDATASIZE
#include "fable_string.h"
#include "engine/NGameText_CDataBank.h"
#include "engine/EThreadedFilePriority.h"

class CBankFileAsyncEntry {
public:
    CCountedPointer<CBankFileAsyncData> BeginReadDataAutoAlloc(unsigned long offset, unsigned long size, EThreadedFilePriority priority);   // 0x009D6100
};
extern EThreadedFilePriority gDataBankReadPriority;        // 0x01396314 (landed descriptive name)

namespace NGameText {
void CDataBankTextEntry::BeginLoading(unsigned long id, CDataBank& bank) const
{
    if (PText.IsNull()) {
        CCountedPointer<CBankFileAsyncEntry> entry = bank.GetAsyncEntry(id);
        CCountedPointer<CBankFileAsyncData> data = entry->BeginReadDataAutoAlloc(0, bank.GetEntryDataSize(id), gDataBankReadPriority);
        PText.Reset(new CTextEntry(data, this));
        bank.AddResource(*PText);
        bank.ResourceList.MakeFreeSpace(0);
    }
    PText->TouchResource();
}
}
