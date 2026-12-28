// CCardDef::Transfer(CPersistContext& context) -- loads or saves the two words of a card definition
// Leaf: ?Transfer@CCardDef@@UAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004EC0B3, 33 bytes, thiscall, `ret 4`, compiled for size; its only reference is slot 18 of the class table 0x01243A44 (at 0x01243A8C).
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callee: CPersistContext::Transfer<long> 0x00431102, for CardName +0x3C and CardVal +0x40.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPERSISTCONTEXT
#include "engine/CCardDef.h"
#include "engine/CPersistContext.h"

void CCardDef::Transfer(CPersistContext& context)
{
    context.Transfer(CardName);
    context.Transfer(CardVal);
}
