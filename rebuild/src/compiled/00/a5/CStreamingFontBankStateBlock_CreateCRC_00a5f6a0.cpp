// CStreamingFontBankStateBlock::CreateCRC() -- the CRC of the whole state block (State +0x04, 0x10 bytes) through CBankStateBlock::CalcCRC
// Leaf: ?CreateCRC@CStreamingFontBankStateBlock@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A5F6A0, 12 bytes (`push 10h ; lea eax,[ecx+4] ; push eax ; call 0x00A00950 ; ret`); slot 2 of vftable
//   0x0129D594 (RTTI .?AVCStreamingFontBankStateBlock@@ : CBankStateBlock).
// Name: FableWin.pdb (0x033B29A0) + Ego_r.pdb (0x00BFFB10) ?CreateCRC@CStreamingFontBankStateBlock@@UAEKXZ; FableWin's body calls ?CalcCRC@CBankStateBlock@@IAEKPAXK@Z
//   (0x00A00950, the landed HP36 unit) as the landed 0x00A00940 CGraphicBankStateBlock::CreateCRC does.
// HP37 (F-HP36-1, item 4b): was the row-local stand-in ?CreateCRC@CStreamingFontBankStateBlock@@QAEHXZ calling ?Helper@CStreamingFontBankStateBlock@@QAEHPAXH@Z. Now
//   engine/CStreamingFontBankStateBlock.h's new FABLE_RETAIL_CSTREAMINGFONTBANKSTATEBLOCK class (CBankStateBlock base, slots 1-3 declared, State opaque at +0x04) with
//   FABLE_RETAIL_CBANKSTATEBLOCK_CALCCRC_OUTOFLINE (the 0x00A00940 form).
#define FABLE_RETAIL_CSTREAMINGFONTBANKSTATEBLOCK
#define FABLE_RETAIL_CBANKSTATEBLOCK_CALCCRC_OUTOFLINE
#include "engine/CStreamingFontBankStateBlock.h"

unsigned long CStreamingFontBankStateBlock::CreateCRC()
{
    return CalcCRC(&State, sizeof(State));
}
