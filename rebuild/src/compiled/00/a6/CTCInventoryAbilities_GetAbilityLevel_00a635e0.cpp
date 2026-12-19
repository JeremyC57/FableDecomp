// CFontDataBank::PeekFontInfo(unsigned long index) const -- the bank's entry `index`: `return Fonts[index];` (CArray<CFontDataBankEntry*> at +0x120)
// Leaf: ?PeekFontInfo@CFontDataBank@@QBEPBVCFontDataBankEntry@@K@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A635E0, 14 bytes: mov eax,[ecx+120h] ; mov ecx,[esp+4] ; mov eax,[eax+ecx*4] ; ret 4
// Name (LF3 link-first, 2026-12-19): Ego_r.pdb + FableWin.pdb ?PeekFontInfo@CFontDataBank@@QBEPBVCFontDataBankEntry@@K@Z (public const). Both PDBs place PeekFontInfo directly after GetFontInfo (Ego_r 0x00C05360 / 0x00C05370), as retail 0x00A635D0 / 0x00A635E0; MAP P1 puts GetFontInfo on 0x00A635D0.
//   Was the shared stand-in ?GetAbilityLevel@S@@QAEJH@Z (six byte-identical bank getters 0x00A5F090..0x00A635E0, a strong duplicate).
#define FABLE_RETAIL_CFONTDATABANK_FONTINFO
#include "engine/CFontDataBank.h"

const CFontDataBankEntry* CFontDataBank::PeekFontInfo(unsigned long index) const
{
    return (*reinterpret_cast<CFontDataBankEntry* const* const*>(Fonts))[index];
}
