// CFontBankStateBlock::CreateCRC() -- the CRC of the whole state block (State +0x04, 0xc bytes) through CBankStateBlock::CalcCRC
// Leaf: ?CreateCRC@CFontBankStateBlock@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A63890, 12 bytes (`push Ch ; lea eax,[ecx+4] ; push eax ; call 0x00A00950 ; ret`); slot 2 of vftable
//   0x0129DA5C (RTTI .?AVCFontBankStateBlock@@ : CBankStateBlock).
// Name: FableWin.pdb (0x033B9460) + Ego_r.pdb (0x00C057F0) ?CreateCRC@CFontBankStateBlock@@UAEKXZ; FableWin's body calls ?CalcCRC@CBankStateBlock@@IAEKPAXK@Z
//   (0x00A00950, the landed HP36 unit) as the landed 0x00A00940 CGraphicBankStateBlock::CreateCRC does.
// HP37 (F-HP36-1, item 4b): was the row-local stand-in ?CreateCRC@CFontBankStateBlock@@QAEHXZ calling ?Helper@CFontBankStateBlock@@QAEHPAXH@Z. Now
//   engine/CFontBankStateBlock.h's new FABLE_RETAIL_CFONTBANKSTATEBLOCK class (CBankStateBlock base, slots 1-3 declared, State opaque at +0x04) with
//   FABLE_RETAIL_CBANKSTATEBLOCK_CALCCRC_OUTOFLINE (the 0x00A00940 form).
#define FABLE_RETAIL_CFONTBANKSTATEBLOCK
#define FABLE_RETAIL_CBANKSTATEBLOCK_CALCCRC_OUTOFLINE
#include "engine/CFontBankStateBlock.h"

unsigned long CFontBankStateBlock::CreateCRC()
{
    return CalcCRC(&State, sizeof(State));
}
