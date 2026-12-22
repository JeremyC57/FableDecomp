// Leaf: ??0CCombatAbilityBlockingData@@QAE@ABV0@@Z
// Inline-budget: #pragma inline_depth(0) round the scaffold DestroyOne only, set back directly after it -- the call of the implicit destructor in it stays a call and ??_G calls 0x00453E1A as in retail; the retail function of this row is compiled outside it.
// CCombatAbilityBlockingData::CCombatAbilityBlockingData(const CCombatAbilityBlockingData&) -- copy constructor: the inlined CCombatAbilityData copy (its vtable, five dwords), own vtable, block angle, two flags, the weapon-class set copied out of line, the weapon class
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00739760, length 91 bytes.
// Callees: the std::set<EWeaponClass> copy constructor @ 0x00738DC0 (labelled "BinaryTree_Clone":
// allocates the head node and clones the source tree). Vtables: 0x01232484 = CCombatAbilityData
// (the inlined base copy constructor's dead store survives), 0x01232DEC = CCombatAbilityBlockingData.
// Retail layout (engine header +4 from +0x30 on, because the PDB set is 16 bytes): base
// CCombatAbilityData 0x18 {vptr, PercentageChance +4, SecondsDuration +8, SecondsToWaitBeforeRepeat
// +0xc, Anim +0x10, InterfaceType +0x14}, BlockAngle +0x18, BlockCanBeBroken +0x1c,
// ForceRecoilWhenBlocking +0x1d, ValidBlockWeaponTypes (set, 12 bytes) +0x20, WeaponClass +0x2c;
// size 0x30. Every scalar is copied with a plain move (the float too), so this is the memberwise
// copy; it is written out as an explicit member-initialiser copy constructor so the symbol is
// emitted out of line.
// Names (2026-12-22, kit B_DELDTOR_3): Ego_r.pdb + FableWin.pdb classes from the shared headers; was CCombatAbilityBlockingData_Retail : CCombatAbilityData_Retail, whose
//   made-up virtual stood in slot 0 of the tables 0x01232484 and 0x01232DEC. The base class is included under the size setting, as in the landed 0x007355F0, so that its deleting
//   destructor here is retail's 29-byte form (0x0044C45E); the body of this row is speed code.
// Pick-any: the file also emits a 5-byte copy of ??1?$set@W4EWeaponClass@@U?$less@W4EWeaponClass@@@std@@V?$allocator@W4EWeaponClass@@@3@@std@@QAE@XZ, a jump to ~_Rb_tree 0x00451B07. Unreached; retail has it at 0x0045358B, where no row stands (nohome_copies.tsv).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CCOMBATABILITYBLOCKINGDATA
#define FABLE_RETAIL_CCOMBATABILITYBLOCKINGDATA_COMPGEN_DTOR
#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_SET_COPY
#include "engine/CDefString.h"
#pragma optimize("s", on)
#include "engine/CCombatAbilityData.h"
#include "engine/CCombatAbilityBlockingData.h"
// 0x00453DE0, seen here as inline and not emitted: VC7.1 takes the mode of the deleting destructor from the first constructor it reads, and retail's 0x004549B2 is size code.
inline CCombatAbilityBlockingData::CCombatAbilityBlockingData(ECombatAbilityInterfaceType interfaceType, EWeaponClass weaponClass)
    : CCombatAbilityData(interfaceType), BlockAngle(120.0f), BlockCanBeBroken(true), ForceRecoilWhenBlocking(true), WeaponClass(weaponClass) { }
#pragma optimize("", on)
CCombatAbilityBlockingData::CCombatAbilityBlockingData(const CCombatAbilityBlockingData& other)
    : CCombatAbilityData(other)
    , BlockAngle(other.BlockAngle)
    , BlockCanBeBroken(other.BlockCanBeBroken)
    , ForceRecoilWhenBlocking(other.ForceRecoilWhenBlocking)
    , ValidBlockWeaponTypes(other.ValidBlockWeaponTypes)
    , WeaponClass(other.WeaponClass)
{
}
#pragma optimize("s", on)
// Template copies and the scaffold below are size code, as retail's 0x00451B07, 0x00453E1A and 0x004549B2.
namespace {
// Fidelity: scaffolding, not retail: an explicit call makes VC7.1 emit the implicit destructor. Never called.
#pragma inline_depth(0)
void DestroyOne(CCombatAbilityBlockingData& data)
{
    data.CCombatAbilityBlockingData::~CCombatAbilityBlockingData();
}
#pragma inline_depth()
}
