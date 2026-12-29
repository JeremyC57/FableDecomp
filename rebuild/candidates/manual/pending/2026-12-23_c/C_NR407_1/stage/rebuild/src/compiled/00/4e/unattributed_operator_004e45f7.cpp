// CThunderBattleDef::operator=(const CThunderBattleDef& other) -- the base's assignment, then the four members in declaration order
// Leaf: ??4CThunderBattleDef@@QAEAAV0@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004E45F7, 45 bytes, thiscall, `ret 4`.
// Name: Ego_r.pdb and FableWin.pdb. CThunderBattleDef::Copy ends in a jump to it (0x004E45F2).
// Callee: CParentDefClassBase::operator= @ 0x00431ED0.
// Members copied: +0x3C, +0x40, +0x44, +0x48, as in engine/CThunderBattleDef.h.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CThunderBattleDef.h"

CThunderBattleDef& CThunderBattleDef::operator=(const CThunderBattleDef& other)
{
    CParentDefClassBase::operator=(other);
    NumGetHitsBeforeStormAttack = other.NumGetHitsBeforeStormAttack;
    NumMissesBeforeStormAttack = other.NumMissesBeforeStormAttack;
    LightningDamage = other.LightningDamage;
    BattleChargeLevel = other.BattleChargeLevel;
    return *this;
}
