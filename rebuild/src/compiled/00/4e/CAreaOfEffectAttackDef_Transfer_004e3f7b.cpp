// CAreaOfEffectAttackDef::Transfer(CPersistContext& context) -- persist TrapIndex, ExplosionIndex, ObstructionRadius and ObstructionLifeTime
// Leaf: ?Transfer@CAreaOfEffectAttackDef@@UAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E3F7B.
// Name: slot 18 of the class table 0x0124318C; Ego_r.pdb 0x0050353A, FableWin.pdb 0x01BBD022.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CAREAOFEFFECTATTACKDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CAreaOfEffectAttackDef.h"
#pragma optimize("s", on)
class CPersistContext { public:
    template <class T> void Transfer(T& value);
};

void CAreaOfEffectAttackDef::Transfer(CPersistContext& context)
{
    context.Transfer(TrapIndex);
    context.Transfer(ExplosionIndex);
    context.Transfer(ObstructionRadius);
    context.Transfer(ObstructionLifeTime);
}
