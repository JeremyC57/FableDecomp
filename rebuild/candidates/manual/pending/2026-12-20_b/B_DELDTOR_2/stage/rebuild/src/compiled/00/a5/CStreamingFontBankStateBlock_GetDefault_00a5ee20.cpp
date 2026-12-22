// CStreamingFontBankStateBlock::GetDefault(CBankStateBlock& block) -- fill the given block with the default font state
// Leaf: ?GetDefault@CStreamingFontBankStateBlock@@UAEXAAVCBankStateBlock@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A5EE20, thiscall `ret 4`; slot 1 of the class table 0x0129D594. No callees.
// Name: Ego_r.pdb + FableWin.pdb. The members are the Ego_r.pdb type record of the nested CStateBlock.
// Naming (2026-12-22, kit B_DELDTOR_2): was a method of the stand-in class CStreamingFontBankStateBlock_Methods.
#define FABLE_RETAIL_CSTREAMINGFONTBANKSTATEBLOCK
#define FABLE_RETAIL_CSTREAMINGFONTBANKSTATEBLOCK_STATE
#include "engine/CStreamingFontBankStateBlock.h"

void CStreamingFontBankStateBlock::GetDefault(CBankStateBlock& block)
{
    CStreamingFontBankStateBlock& other = static_cast<CStreamingFontBankStateBlock&>(block);
    other.State.FontHeight = 0;
    other.State.FontWeight = 400;
    other.State.MinSpacing = 0;
    other.State.Italics = false;
}
