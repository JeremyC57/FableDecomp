// CBalverineBattleDef::Transfer(CPersistContext& context) -- persist SecondsBetweenLunges, LungeAttackDamage and TimeInTrees
// Leaf: ?Transfer@CBalverineBattleDef@@UAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E3C24.
// Name: slot 18 of the class table 0x01242F74; Ego_r.pdb 0x00500A13, FableWin.pdb 0x01BA1FB5.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CBALVERINEBATTLEDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CBalverineBattleDef.h"
#pragma optimize("s", on)
class CPersistContext { public:
    template <class T> void Transfer(T& value);
};

void CBalverineBattleDef::Transfer(CPersistContext& context)
{
    context.Transfer(SecondsBetweenLunges);
    context.Transfer(LungeAttackDamage);
    context.Transfer(TimeInTrees);
}
