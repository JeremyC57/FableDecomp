// CStreamingFontDataBank::PeekFontInfo(unsigned long index) const -- the bank's entry `index`: `return Fonts[index];` (CArray<CStreamingFontDataBankEntry*> at +0x178)
// Leaf: ?PeekFontInfo@CStreamingFontDataBank@@QBEPBVCStreamingFontDataBankEntry@@K@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A5F090, 14 bytes: mov eax,[ecx+178h] ; mov ecx,[esp+4] ; mov eax,[eax+ecx*4] ; ret 4
// Name (LF3 link-first, 2026-12-19): Ego_r.pdb + FableWin.pdb ?PeekFontInfo@CStreamingFontDataBank@@QBEPBVCStreamingFontDataBankEntry@@K@Z (public const). Both PDBs place PeekFontInfo directly before GetFontInfo (Ego_r 0x00BFF5F0 / 0x00BFF600), as retail 0x00A5F090 / 0x00A5F0A0; MAP P1 puts GetFontInfo on 0x00A5F0A0.
//   Was the shared stand-in ?GetAbilityLevel@S@@QAEJH@Z (six byte-identical bank getters 0x00A5F090..0x00A635E0, a strong duplicate).
#define FABLE_RETAIL_CSTREAMINGFONTDATABANK_FONTINFO
#include "engine/CStreamingFontDataBank.h"

const CStreamingFontDataBankEntry* CStreamingFontDataBank::PeekFontInfo(unsigned long index) const
{
    return (*reinterpret_cast<CStreamingFontDataBankEntry* const* const*>(Fonts))[index];
}
