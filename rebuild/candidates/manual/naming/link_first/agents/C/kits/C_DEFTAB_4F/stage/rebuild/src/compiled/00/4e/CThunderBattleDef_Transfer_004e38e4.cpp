// CThunderBattleDef::Transfer(CPersistContext& context) -- persist NumGetHitsBeforeStormAttack, NumMissesBeforeStormAttack, LightningDamage and BattleChargeLevel
// Leaf: ?Transfer@CThunderBattleDef@@UAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E38E4.
// Name: slot 18 of the class table 0x01242D04; Ego_r.pdb 0x00500569, FableWin.pdb 0x01BA1083.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "engine/CThunderBattleDef.h"
#pragma optimize("s", on)
class CPersistContext { public:
    template <class T> void Transfer(T& value);
};

void CThunderBattleDef::Transfer(CPersistContext& context)
{
    context.Transfer(NumGetHitsBeforeStormAttack);
    context.Transfer(NumMissesBeforeStormAttack);
    context.Transfer(LightningDamage);
    context.Transfer(BattleChargeLevel);
}
