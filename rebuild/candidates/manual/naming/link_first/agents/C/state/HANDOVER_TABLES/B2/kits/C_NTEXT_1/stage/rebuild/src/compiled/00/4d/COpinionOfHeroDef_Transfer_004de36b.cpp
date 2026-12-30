// COpinionOfHeroDef::Transfer(CPersistContext& context) -- the five members in the order of the class
// Leaf: ?Transfer@COpinionOfHeroDef@@UAEXAAVCPersistContext@@@Z
// Name: all three PDBs. Retail: Fable.exe (TLC, VC7.1) @ 0x004DE36B, 68 bytes.
// Slot 18 of the class table.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_COPINIONOFHERODEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CPersistContext.h"
#include "engine/COpinionOfHeroDef.h"
#pragma optimize("s", on)

void COpinionOfHeroDef::Transfer(CPersistContext& context)
{
    context.Transfer(ThreatenGift);
    context.Transfer(WillAttackCriminals);
    context.Transfer(Personality);
    context.Transfer(ReactionMask);
    context.Transfer(DeedMask);
}
