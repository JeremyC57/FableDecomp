// CCombatAbilityBlockingData::CCombatAbilityBlockingData(ECombatAbilityInterfaceType, EWeaponClass) -- the base constructor 0x0044C3EE, own class table 0x01232DEC, a 120-degree block angle, both flags true, an empty weapon set, the weapon class
// Leaf: ??0CCombatAbilityBlockingData@@QAE@W4ECombatAbilityInterfaceType@@W4EWeaponClass@@@Z
// Inline-budget: #pragma inline_depth(0) round the scaffold DestroyOne only, set back directly after it -- the call of the implicit destructor in it stays a call and VC7.1 emits 0x00453E1A, which retail has out of line; the retail function of this row is compiled outside it.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00453DE0, 54 bytes.
// Naming (2026-12-22, kit B_DELDTOR_3): Ego_r.pdb + FableWin.pdb; was built on private stand-ins with long parameters and a made-up slot 0.
// Unit: retail has the constructor, 0x00453E16 and 0x00453E1A in a row; this text gives all of them and 0x004549B2.
// Pick-any: the file also emits a 5-byte copy of ??1?$set@W4EWeaponClass@@U?$less@W4EWeaponClass@@@std@@V?$allocator@W4EWeaponClass@@@3@@std@@QAE@XZ, a jump to ~_Rb_tree 0x00451B07. Unreached; retail has it at 0x0045358B, where no row stands (nohome_copies.tsv).
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CCOMBATABILITYBLOCKINGDATA
#define FABLE_RETAIL_CCOMBATABILITYBLOCKINGDATA_COMPGEN_DTOR
#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE
#include "engine/CDefString.h"
#include "engine/CCombatAbilityData.h"
#include "engine/CCombatAbilityBlockingData.h"

CCombatAbilityBlockingData::CCombatAbilityBlockingData(ECombatAbilityInterfaceType interfaceType, EWeaponClass weaponClass)
    : CCombatAbilityData(interfaceType)
    , BlockAngle(120.0f)
    , BlockCanBeBroken(true)
    , ForceRecoilWhenBlocking(true)
    , WeaponClass(weaponClass)
{
}

namespace {
// Fidelity: scaffolding, not retail: an explicit call makes VC7.1 emit the implicit destructor 0x00453E1A, which ??_G 0x004549B2 then calls as in retail. Never called.
#pragma inline_depth(0)
void DestroyOne(CCombatAbilityBlockingData& data)
{
    data.CCombatAbilityBlockingData::~CCombatAbilityBlockingData();
}
#pragma inline_depth()
}
