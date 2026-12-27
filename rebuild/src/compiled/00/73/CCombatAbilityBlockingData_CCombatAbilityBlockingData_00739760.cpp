// CCombatAbilityBlockingData::CCombatAbilityBlockingData(const CCombatAbilityBlockingData&) -- the memberwise copy: the base (expanded), the block angle, two flags, the set of weapon classes, the weapon class
// Leaf: ??0CCombatAbilityBlockingData@@QAE@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00739760, 93 bytes, thiscall, `ret 4`, returns this.
// Name: Ego_r.pdb and FableWin.pdb. It stores the class tables 0x01232484 (CCombatAbilityData) and 0x01232DEC (CCombatAbilityBlockingData), RTTI.
// Callee: the copy constructor of set<EWeaponClass> 0x00738DC0.
// The class records of Ego_r.pdb and FableWin.pdb mark the copy constructor compiler-generated: it is not declared, and VC7.1 makes the whole body.
// Settings: this function is compiled for speed; the classes are read under the size setting, as in the landed 0x007355F0, so that the deleting destructors 0x0044C45E and 0x004549B2
//   and the template copies (0x00451B07, 0x00453E1A) have the size-optimized form of Fable.exe.
// Pick-any: the file also gives a 5-byte copy of ??1?$set@W4EWeaponClass@@U?$less@W4EWeaponClass@@@std@@V?$allocator@W4EWeaponClass@@@3@@std@@QAE@XZ, a jump to ~_Rb_tree 0x00451B07. Unreached; retail has it at 0x0045358B, where no row stands (nohome_copies.tsv).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CCOMBATABILITYBLOCKINGDATA
#define FABLE_RETAIL_CCOMBATABILITYBLOCKINGDATA_COMPGEN_DTOR
#define FABLE_RETAIL_CCOMBATABILITYBLOCKINGDATA_IMPLICIT_COPY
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
namespace {
// Fidelity: scaffolding, not retail: a copy makes VC7.1 emit the implicit copy constructor. Never called.
void* CopyOne(const CCombatAbilityBlockingData& other) { return new CCombatAbilityBlockingData(other); }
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
