// CFontBankStateBlock::Set(const CBankStateBlock* block) -- copy the other block's state, member by member
// Leaf: ?Set@CFontBankStateBlock@@MAEXPBVCBankStateBlock@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A632F0, thiscall `ret 4`; slot 3 of the class table 0x0129DA5C. No callees.
// Name: Ego_r.pdb + FableWin.pdb. The members are the Ego_r.pdb type record of the nested CStateBlock.
// Naming (2026-12-22, kit B_DELDTOR_2): was ?Set@C@@QAEXAAUP@@@Z on two one-letter stand-ins.
#define FABLE_RETAIL_CFONTBANKSTATEBLOCK
#define FABLE_RETAIL_CFONTBANKSTATEBLOCK_STATE
#include "engine/CFontBankStateBlock.h"

void CFontBankStateBlock::Set(const CBankStateBlock* block)
{
    const CFontBankStateBlock* other = static_cast<const CFontBankStateBlock*>(block);
    State.FontHeight = other->State.FontHeight;
    State.FontWeight = other->State.FontWeight;
    State.Italics = other->State.Italics;
}
