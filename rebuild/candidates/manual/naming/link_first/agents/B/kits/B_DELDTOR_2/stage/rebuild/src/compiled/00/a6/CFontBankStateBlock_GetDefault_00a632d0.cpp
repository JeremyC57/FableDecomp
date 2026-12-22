// CFontBankStateBlock::GetDefault(CBankStateBlock& block) -- fill the given block with the default font state
// Leaf: ?GetDefault@CFontBankStateBlock@@UAEXAAVCBankStateBlock@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A632D0, thiscall `ret 4`; slot 1 of the class table 0x0129DA5C. No callees.
// Name: Ego_r.pdb + FableWin.pdb. The members are the Ego_r.pdb type record of the nested CStateBlock.
// Naming (2026-12-22, kit B_DELDTOR_2): was a free __stdcall function on a local model.
#define FABLE_RETAIL_CFONTBANKSTATEBLOCK
#define FABLE_RETAIL_CFONTBANKSTATEBLOCK_STATE
#include "engine/CFontBankStateBlock.h"

void CFontBankStateBlock::GetDefault(CBankStateBlock& block)
{
    CFontBankStateBlock& other = static_cast<CFontBankStateBlock&>(block);
    other.State.FontHeight = 0;
    other.State.FontWeight = 400;
    other.State.Italics = false;
}
