// Leaf: ?ReleaseFont@CFontManager@@QAEXABVCCharString@@@Z
// CFontManager::ReleaseFont(long key) -- find the font entry for `key` in the static bank (symbol map pointer at +0x14, bank at +4) or else the streaming bank (map pointer at +0x1c, bank at +0xc); when the entry says it can be unloaded (CanUnload, virtual slot 2) unload it (Unload, virtual slot 3)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009E2B40, length 96 bytes.
// Callees: CSymbolMap::FindSymbol @ 0x009E51C0 (a bool in al) and Lookup @ 0x009E5120 on the two maps, the banks' entry accessors @ 0x00A635D0 / 0x00A5F0A0
// (`[bank+120h][index]`; labelled "CTCInventoryAbilities::GetAbilityLevel", propagated), virtual slots 2 (+8, a bool) and 3 (+0xc) of the entry. Shape: the two maps are POINTER members (re-read for each call), the key
// kept in edi and its push hoisted above the branch (both arms call with it first), the entry pointer in esi, `ret 4`.
// Name (LF3 link-first, 2026-12-19, kit LF3_DATABANK_2): the bank accessors are ?GetFontInfo@CFontDataBank@@QBEPAVCFontDataBankEntry@@K@Z (0x00A635D0)
//   and ?GetFontInfo@CStreamingFontDataBank@@QBEPAVCStreamingFontDataBankEntry@@K@Z (0x00A5F0A0), Ego_r.pdb + FableWin.pdb (was local
//   CFontBank_009e2b40 / CFontBankB_009e2b40::GetEntry views). The entries' slots 2/3 are CanUnload/Unload from the shared entry headers (VIRTUAL_MODEL opt-ins, PDB names).
//   The two entry classes share no base with these slots (RTTI: CBaseClassNonCopyable only), so each arm makes its own two virtual calls;
//   VC7.1 merges the identical tails into the one `entry in esi` sequence above.
#define FABLE_RETAIL_CFONTDATABANKENTRY_VIRTUAL_MODEL
#define FABLE_RETAIL_CSTREAMINGFONTDATABANKENTRY_VIRTUAL_MODEL
#define FABLE_RETAIL_CFONTDATABANK_FONTINFO
#define FABLE_RETAIL_CSTREAMINGFONTDATABANK_FONTINFO
#include "engine/CFontDataBankEntry.h"
#include "engine/CStreamingFontDataBankEntry.h"
#include "engine/CFontDataBank.h"
#include "engine/CStreamingFontDataBank.h"
class CCharString;
class CSymbolMap { public:
    unsigned char _body[0x8];
    bool SymbolExists(const CCharString& key) const;   // 0x009E51C0 ?SymbolExists@CSymbolMap@@QBE_NABVCCharString@@@Z
    long GetSymbolSLONG(const CCharString& key) const; // 0x009E5120 ?GetSymbolSLONG@CSymbolMap@@QBEJABVCCharString@@@Z
};

class CFontManager { public:
    long                 m_0;
    CFontDataBank*       m_pStaticBank;            // +0x04
    long                 m_8;
    CStreamingFontDataBank* m_pStreamingBank;      // +0x0c
    long                 m_10;
    CSymbolMap*          m_pStaticMap;             // +0x14
    long                 m_18;
    CSymbolMap*          m_pStreamingMap;          // +0x1c
    void ReleaseFont(const CCharString& key);      // ?ReleaseFont@CFontManager@@QAEXABVCCharString@@@Z
};

void CFontManager::ReleaseFont(const CCharString& key)
{
    if (m_pStaticMap->SymbolExists(key)) {
        CFontDataBankEntry* entry = m_pStaticBank->GetFontInfo(m_pStaticMap->GetSymbolSLONG(key));
        if (entry->CanUnload())
            entry->Unload();
    } else if (m_pStreamingMap->SymbolExists(key)) {
        CStreamingFontDataBankEntry* entry = m_pStreamingBank->GetFontInfo(m_pStreamingMap->GetSymbolSLONG(key));
        if (entry->CanUnload())
            entry->Unload();
    }
}