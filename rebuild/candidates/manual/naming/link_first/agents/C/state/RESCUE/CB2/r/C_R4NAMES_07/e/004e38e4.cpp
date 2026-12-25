// public: virtual void __thiscall CThunderBattleDef::Transfer(CPersistContext &)
// Leaf: ?Transfer@CThunderBattleDef@@UAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E38E4.
// Name: as in the PDB name sets; the class is the one of the shared header.
#pragma optimize("s",on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CThunderBattleDef.h"

class CPersistContext { public:                       // typed transfer helpers: each starts `push 0x122d70e ; call 0x404500` (CheckCRC)
    template <class T> void Transfer(T& value);                  // 0x00431102 Transfer(long&)
};

void CThunderBattleDef::Transfer(CPersistContext& context)
{
    context.Transfer(NumGetHitsBeforeStormAttack);
    context.Transfer(NumMissesBeforeStormAttack);
    context.Transfer(LightningDamage);
    context.Transfer(BattleChargeLevel);
}
