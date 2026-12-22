// CStreamingFontBankStateBlock::Set(const CBankStateBlock* block) -- copy the other block's state, member by member
// Leaf: ?Set@CStreamingFontBankStateBlock@@MAEXPBVCBankStateBlock@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A5EE40, thiscall `ret 4`; slot 3 of vftable 0x0129D594 (RTTI .?AVCStreamingFontBankStateBlock@@). No callees.
// Name: Ego_r.pdb + FableWin.pdb, protected virtual. The members are the Ego_r.pdb type record of the nested CStateBlock.
// Naming (2026-12-22, kit B_DELDTOR_2): was ?Set@C@@QAEXAAUP@@@Z on two one-letter stand-ins, a name two rows shared.
#define FABLE_RETAIL_CSTREAMINGFONTBANKSTATEBLOCK
#define FABLE_RETAIL_CSTREAMINGFONTBANKSTATEBLOCK_STATE
#include "engine/CStreamingFontBankStateBlock.h"

void CStreamingFontBankStateBlock::Set(const CBankStateBlock* block)
{
    const CStreamingFontBankStateBlock* other = static_cast<const CStreamingFontBankStateBlock*>(block);
    State.FontHeight = other->State.FontHeight;
    State.FontWeight = other->State.FontWeight;
    State.MinSpacing = other->State.MinSpacing;
    State.Italics = other->State.Italics;
}
