// CCombatAbilityBlockingData::CCombatAbilityBlockingData(const CCombatAbilityBlockingData&) -- copy constructor: the inlined CCombatAbilityData copy (its vtable, five dwords), own vtable, block angle, two flags, the weapon-class set copied out of line, the weapon class
// Leaf: ??0CCombatAbilityBlockingData@@QAE@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00739760, length 91 bytes.
// Callees: the std::set<EWeaponClass> copy constructor @ 0x00738DC0. Vtables: 0x01232484 = CCombatAbilityData (the inlined base
//   copy constructor's dead store survives), 0x01232DEC = CCombatAbilityBlockingData.
// Names (wfr3 C07): moved off the row-local CCombatAbilityBlockingData_Retail / CCombatAbilityData_Retail / CRetailSet_EWeaponClass
//   models onto engine/CCombatAbilityBlockingData.h and engine/CCombatAbilityData.h (the landed 0x007355F0 define set; the header
//   declares this out-of-line copy constructor) and stlport/fable_map.h (FABLE_RETAIL_STLP_SET_COPY: the set copy declared only, as
//   retail calls 0x00738DC0), so the self is ??0CCombatAbilityBlockingData@@QAE@ABV0@@Z (Ego_r / FableWin), the call binds
//   ??0?$set@W4EWeaponClass@@U?$less@W4EWeaponClass@@@std@@V?$allocator@W4EWeaponClass@@@3@@std@@QAE@ABV01@@Z and the vftable
//   ??_7CCombatAbilityBlockingData@@6B@ (were the _Retail / CRetailSet_EWeaponClass stand-ins).
// Retail layout: base CCombatAbilityData 0x18 {vptr, PercentageChance +4, SecondsDuration +8, SecondsToWaitBeforeRepeat +0xc,
//   Anim +0x10, InterfaceType +0x14}, BlockAngle +0x18, BlockCanBeBroken +0x1c, ForceRecoilWhenBlocking +0x1d,
//   ValidBlockWeaponTypes (set, 12 bytes) +0x20, WeaponClass +0x2c; size 0x30.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CCOMBATABILITYBLOCKINGDATA
#define FABLE_RETAIL_STLP_SET_COPY
#include "engine/CCombatAbilityBlockingData.h"

CCombatAbilityBlockingData::CCombatAbilityBlockingData(const CCombatAbilityBlockingData& other)
    : CCombatAbilityData(other)
    , BlockAngle(other.BlockAngle)
    , BlockCanBeBroken(other.BlockCanBeBroken)
    , ForceRecoilWhenBlocking(other.ForceRecoilWhenBlocking)
    , ValidBlockWeaponTypes(other.ValidBlockWeaponTypes)
    , WeaponClass(other.WeaponClass)
{
}
