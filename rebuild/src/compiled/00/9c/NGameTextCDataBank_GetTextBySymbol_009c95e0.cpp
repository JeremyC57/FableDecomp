// NGameText::CDataBank::GetTextBySymbol(const CCharString& symbol) const -- the wide text of a symbol: CRC the symbol, look the entry up, and when it is a plain text entry (data type 0) return a copy of its text; otherwise return the bank's empty string
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009C95E0, length 150 bytes (`ret 8`: hidden result + symbol).
// Callees: CCRC::Calc @ 0x004014A0 (`__fastcall(0, chars, length)`, the symbol's CRC; "" @ 0x0129AAF4 for a null string),
// CDataBank::LookupValue(unsigned long) @ 0x009CC410 (entry index, 0 = none), CDataBank::GetEntryDataType(unsigned long)
// @ 0x009CC210, CDataBank::GetPGroupEntry(unsigned long, bool) @ 0x009C9070 (returns CIVCountedPointer<const CGroupEntry> by
// value through the hidden pointer), CWideString::CWideString(const CWideString&) @ 0x0099B720 (the entry's text at +0x28,
// or the empty wide string 0x013BCA24).
// Shape: length then text are read through two null-case-first accessors (VC evaluates the right-hand argument first);
// the counted pointer returned by value is a NAMED local homed in the dead `symbol` argument slot (re-read from the slot:
// `mov esi,[esp+10h]`; reading the temporary's member uses the returned eax); the release is written by hand on the
// pointer local through an inline guard after the text copy (`dec [esi+4] ; jne ; call [vtable+4]`): a destructor on the
// counted-pointer object re-reads the slot at every use.
// Name fix (agentNF26, 2026-11-12, FAM09 follow-up): 0x013BCA24 is CWideString::NullString (?NullString@CWideString@@2V1@A, public static;
//   Ego_r.pdb + FableWin.pdb `dynamic initializer for 'CWideString::NullString'', initializer 0x01223DA0 landed by agentFAM09); was g_emptyWideString_013bca24.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   NF47 (round 7): 0x009CC410 is Ego_r.pdb 0x00B1A5C0 / FableWin.pdb 0x02F978C0 ?FindIndexBySymbolCRC@CBankFile@@QBEKK@Z, the base
//   member this bank calls on itself (NGameText::CDataBank : CBankFile); was the made-up NGameText::CDataBank::LookupValue (in neither
//   PDB). The local CBankFile model is replaced by engine/CBankFile.h (ENTRYQUERY: GetEntryDataType 0x009CC210; FINDINDEXBYSYMBOLCRC).
//   The row's own NGameText::CDataBank / CTextEntry models stay (the text member +0x28 has no header opt-in yet).
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/005ac10e/respell/009c95e0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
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
