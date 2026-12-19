// CFontManager::GetStreamingFont(unsigned long index) -- fetch font `index` from the font manager's streaming font data bank as a counted CFontBank pointer and point the font back at this manager
// Leaf: ?GetStreamingFont@CFontManager@@QAE?AV?$CCountedPointer@VCFontBank@@@@K@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009E2C10, length 104 bytes (twin of 0x009E2BA0 GetStaticFont).
// Identity: the manifest label "CManager::GetEmbeddedEventNames" is wrong -- the PDB symbols (egor_signatures) list
//   ?GetStreamingFont@CFontManager@@QAE?AV?$CCountedPointer@VCFontBank@@@@K@Z; CFontBank::PManager (+0xc) receives `this`.
// Callees: CStreamingFontDataBank::PeekFontInfo @ 0x00A5F090 (manifest label CTCInventoryAbilities::GetAbilityLevel is a byte-twin), CStreamingFontDataBankEntry::AcquireFont @ 0x00A5F1C0 (manifest CFontDataBankEntry::AcquireFont), operator delete @ 0x00BFE9BC.
// Layout (PDB CFontManager): PStreamingFontDataBank (+0x0c) CCountedPointer whose Data is the bank; CFontBank (PDB, 0x10) PManager +0x0c.
// Shape: `CCountedPointer<T> p = ...; return p;` -- VC7.1 has no NRVO, so the hidden-result copy (count +1) and the local's release
//   (count -1, delete function + operator delete on zero) both appear; the local's hidden-return slot is pushed before GetFontInfo's argument.
// Name (NF222, family q12402): the callee 0x00A5F1C0 is ?AcquireFont@CStreamingFontDataBankEntry@@QBE?AV?$CCountedPointer@VCFontBank@@@@XZ (const;
//   Ego_d / Ego_r / FableWin.pdb), the spelling its self row binds in the same hand-back; was the non-const QAE spelling.
// Name (LF3 link-first, 2026-12-19): the bank accessor at 0x00A5F090 is ?PeekFontInfo@CStreamingFontDataBank@@QBEPBVCStreamingFontDataBankEntry@@K@Z (Ego_r.pdb + FableWin.pdb order,
//   kit LF3_DATABANK_1); was the GetFontInfo spelling, which belongs to its byte-identical neighbour. Letters only, bytes unchanged.
void __cdecl operator delete(void* p);             // 0x00BFE9BC
#include "engine/CCountedPointer.h"
class CFontManager;
class CFontBank { public:                                 // PDB, 0x10
    void*          _vptr;                          // +0x00
    unsigned long  FontHeight;                     // +0x04
    void*          Name;                           // +0x08 CCharString
    CFontManager*  PManager;                       // +0x0c
};
class CStreamingFontDataBankEntry { public:
    CCountedPointer<CFontBank> AcquireFont() const;   // 0x00A5F1C0
};
class CStreamingFontDataBank { public:
    const CStreamingFontDataBankEntry* PeekFontInfo(unsigned long index) const;   // 0x00A5F090
};
class CFontDataBank;
class CFontManager { public:
    void*                                   _vptr;
    CCountedPointer<CFontDataBank>          PFontDataBank;            // +0x04
    CCountedPointer<CStreamingFontDataBank> PStreamingFontDataBank;   // +0x0c
    CCountedPointer<CFontBank> GetStreamingFont(unsigned long index);
};
CCountedPointer<CFontBank> CFontManager::GetStreamingFont(unsigned long index)
{
    CCountedPointer<CFontBank> font = PStreamingFontDataBank->PeekFontInfo(index)->AcquireFont();
    font->PManager = this;
    return font;
}