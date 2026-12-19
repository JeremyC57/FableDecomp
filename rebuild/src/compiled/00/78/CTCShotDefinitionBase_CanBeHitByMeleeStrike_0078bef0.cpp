// CTCBerserk::CanBerserkBlock -- LF1 link-first respell (group 1)
// Leaf: ?CanBerserkBlock@CTCBerserk@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0078BEF0
// Name (LF1 link-first, 2026-12-19): Ego_r.pdb 0x00792F50 + FableWin.pdb 0x0267ACC0 ?CanBerserkBlock@CTCBerserk@@QBE_NXZ, right after the landed GetWeaponTrailAttack / GetWeaponTrailKnockDown 0x0078BED0 / 0x0078BEE0 in both PDB orders (PDef +0x68 -> CSpecialAbilitiesBerserkDef::CanBlockWhileBerserked +0x180).
//   Was the stand-in `CanBeHitByMeleeStrike` (made-up CTCShotDefinitionBase view).
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#include "engine/C3DVector.h"
#include "engine/ETCInterfaceType.h"
#define FABLE_RETAIL_CTCBERSERK_HIT_EFFECT
#define FABLE_RETAIL_CTCBERSERK_CANBERSERKBLOCK
#include "engine/CTCBerserk.h"
#include "engine/CSpecialAbilitiesBerserkDef.h"

bool CTCBerserk::CanBerserkBlock() const
{
    return PDef->CanBlockWhileBerserked;
}
