// Find localized text by its CRC and retain the entry until the copy completes.
// Leaf: ?GetTextBySymbol@CDataBank@NGameText@@QBE?BVCWideString@@ABVCCharString@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CWIDESTRING_NULLSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CBANKFILE_FINDINDEXBYSYMBOLCRC
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_MEMBER
#define FABLE_RETAIL_NGAMETEXT_DATABANK_GROUPTEXT
#define FABLE_RETAIL_NGAMETEXT_GETPGROUPENTRY
#define FABLE_RETAIL_NGAMETEXT_GETPTEXTENTRY
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CRESOURCE_TOUCHRESOURCE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCELIST_MAKEFREESPACE
#define FABLE_RETAIL_C3DANIMATIONINFO_BUILD
#include "fable_string.h"
#include "engine/NGameText_CDataBank.h"

namespace NGameText {

inline bool CDataBankTextEntry::IsLoaded() const
{
    if (!PText.IsNull()) {
        if (PText->PFileData.IsNull() || PText->PFileData->IsFinished())
            return true;
    }
    return false;
}

inline const CDataBankTextEntry* CDataBank::GetTextInfo(unsigned long index) const
{
    if (GetEntryDataType(index) == 0)
        return static_cast<const CDataBankTextEntry*>(Entries[index]);
    return 0;
}

inline void CDataBank::BeginLoadingText(unsigned long entryIndex) const
{
    const CDataBankTextEntry* info = GetTextInfo(entryIndex);
    if (info)
        info->BeginLoading(entryIndex, const_cast<CDataBank&>(*this));
}

inline CIVCountedPointer<const CTextEntry> CDataBank::GetPTextEntry(unsigned long index, bool wait) const
{
    const CDataBankTextEntry* info = GetTextInfo(index);
    if (info) {
        const_cast<CDataBank*>(this)->AsyncUpdatePending();
        if (info->IsLoaded() || wait) {
            if (info->PText.IsNull()) {
                BeginLoadingText(index);
                info->BuildText();
                const_cast<CDataBank*>(this)->ResourceList.MakeFreeSpace(0);
            } else if (!info->PText->PFileData.IsNull()) {
                info->BuildText();
            }
            info->PText->TouchResource();
            return info->PText;
        }
        BeginLoadingText(index);
    }
    return CIVCountedPointer<const CTextEntry>();
}

const CWideString CDataBank::GetTextBySymbol(const CCharString& symbol) const
{
    unsigned long index = FindIndexBySymbolCRC(symbol.GetCRC());
    if (index > 0 && GetEntryDataType(index) == 0) {
        CIVCountedPointer<const CTextEntry> entry = GetPTextEntry(index, true);
        if (!entry.IsNull())
            return entry->Text;
    }
    return CWideString::NullString;
}
}
