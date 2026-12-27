// CTCHeroRangedAttacks::GetShotAccuracyFraction() const -- the accuracy in percent as a fraction
// Leaf: ?GetShotAccuracyFraction@CTCHeroRangedAttacks@@QBEMXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00789A80, 10 bytes, thiscall, plain `ret`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_FIRE_RANGED_WEAPON
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#include "engine/ETCInterfaceType.h"
#include "engine/CTCHeroRangedAttacks.h"

float CTCHeroRangedAttacks::GetShotAccuracyFraction() const
{
    return Accuracy * 0.01f;
}
