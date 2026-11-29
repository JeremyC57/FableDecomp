// `return this->ptr != 0;` (xor/test/setne). __fastcall this=ecx.
// Leaf: ?IsLoaded@CStreamingFontDataBankEntry@@UBE_NXZ
// Header port (HP7, 2026-11-29; item 2, gen_port.py): the row's local model `T` replaced by the shared header
//   engine/CStreamingFontDataBankEntry.h (declaration line 22, virtual, opt-in FABLE_RETAIL_CSTREAMINGFONTDATABANKENTRY_VIRTUAL_MODEL); defined on the real class in
//   the Ego_r.pdb / FableWin.pdb spelling. Was ?IsSet@T@@QAE_NXZ. Fields by offset: ptr -> Font_Data.
#define FABLE_RETAIL_CSTREAMINGFONTDATABANKENTRY_VIRTUAL_MODEL
#include "engine/CStreamingFontDataBankEntry.h"
bool CStreamingFontDataBankEntry::IsLoaded() const
{ return this->Font_Data != 0; }