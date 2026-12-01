// CGraphicBankStateBlock::CreateCRC() -- the CRC of the whole state block (State +0x04, 0x60 bytes) through CBankStateBlock::CalcCRC
// Leaf: ?CreateCRC@CGraphicBankStateBlock@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A00940, 12 bytes (`push 60h ; lea eax,[ecx+4] ; push eax ; call 0x00A00950 ; ret`); vftable slot 2.
// NF563 (2026-12-01, NF554-1 slot-named row, slot 2 of vftable 0x0129C888, RTTI .?AVCGraphicBankStateBlock@@): onto
//   engine/CGraphicBankStateBlock.h (FABLE_RETAIL_CGRAPHICBANKSTATEBLOCK, slot 2 declaration); Ego_r.pdb 0x009CEF80 / FableWin.pdb 0x02D96820
//   ?CreateCRC@CGraphicBankStateBlock@@UAEKXZ. Second check (NF542-2): FableWin's body calls ?CalcCRC@CBankStateBlock@@IAEKPAXK@Z once with
//   (&State, 0x60), as retail calls 0x00A00950 (thiscall, `ret 8`, the CRC loop of CCRC::Calc expanded: FableWin's CalcCRC is that wrapper);
//   Ego_r expands both. The callee was bound only under the stand-in ?Helper@C@@QAEHPAXH@Z (R499-2): it moves to the PDB CalcCRC through the
//   header-lane opt-in FABLE_RETAIL_CBANKSTATEBLOCK_CALCCRC_OUTOFLINE (engine/CBankStateBlock.h declares CalcCRC only inline, under PASS29).
//   Was the row-local stand-in ?CreateCRC@C@@QAEHXZ.
// HP36 (RHP34-1 unit): lands with 0x00A00950 (self respelled to CalcCRC) and 0x00A25040 (no CalcCRC copy) in one unit.
#define FABLE_RETAIL_CGRAPHICBANKSTATEBLOCK
#define FABLE_RETAIL_CBANKSTATEBLOCK_CALCCRC_OUTOFLINE
#include "engine/CGraphicBankStateBlock.h"

unsigned long CGraphicBankStateBlock::CreateCRC()
{
    return CalcCRC(&State, sizeof(State));
}
