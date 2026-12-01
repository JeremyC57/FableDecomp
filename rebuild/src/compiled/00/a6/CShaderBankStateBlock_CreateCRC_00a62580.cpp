// CShaderBankStateBlock::CreateCRC() -- the CRC of the whole state block (State +0x04, 0x8 bytes) through CBankStateBlock::CalcCRC
// Leaf: ?CreateCRC@CShaderBankStateBlock@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A62580, 12 bytes (`push 8h ; lea eax,[ecx+4] ; push eax ; call 0x00A00950 ; ret`); slot 2 of vftable
//   0x0129D630 (RTTI .?AVCShaderBankStateBlock@@ : CBankStateBlock).
// Name: FableWin.pdb (0x0336E880) + Ego_r.pdb (0x00BDFA60) ?CreateCRC@CShaderBankStateBlock@@UAEKXZ; FableWin's body calls ?CalcCRC@CBankStateBlock@@IAEKPAXK@Z
//   (0x00A00950, the landed HP36 unit) as the landed 0x00A00940 CGraphicBankStateBlock::CreateCRC does.
// HP37 (F-HP36-1, item 4b): was the row-local stand-in ?CreateCRC@CShaderBankStateBlock@@QAEHXZ calling ?Helper@CShaderBankStateBlock@@QAEHPAXH@Z. Now
//   engine/CShaderBankStateBlock.h's new FABLE_RETAIL_CSHADERBANKSTATEBLOCK class (CBankStateBlock base, slots 1-3 declared, State opaque at +0x04) with
//   FABLE_RETAIL_CBANKSTATEBLOCK_CALCCRC_OUTOFLINE (the 0x00A00940 form).
#define FABLE_RETAIL_CSHADERBANKSTATEBLOCK
#define FABLE_RETAIL_CBANKSTATEBLOCK_CALCCRC_OUTOFLINE
#include "engine/CShaderBankStateBlock.h"

unsigned long CShaderBankStateBlock::CreateCRC()
{
    return CalcCRC(&State, sizeof(State));
}
