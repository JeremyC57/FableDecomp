// CCombatAbilityBlockDefBase::CCombatAbilityBlockDefBase(ECombatAbilityInterfaceType, EWeaponClass) -- base CSubDefClassBase(), own vtable, then the CCombatAbilityBlockingData member at +0x28 built from both arguments
// Leaf: ??0CCombatAbilityBlockDefBase@@QAE@W4ECombatAbilityInterfaceType@@W4EWeaponClass@@@Z
// Naming (NF536, 2026-11-30): Ego_r.pdb / FableWin.pdb ??0CCombatAbilityBlockDefBase@@QAE@W4ECombatAbilityInterfaceType@@W4EWeaponClass@@@Z: the two
//   arguments are the enums ECombatAbilityInterfaceType / EWeaponClass; engine/CCombatAbilityBlockDefBase.h declares this constructor
//   under FABLE_RETAIL_CCOMBATABILITYBLOCKDEFBASE_CTOR. The member constructor 0x00453DE0 has its PDB name here too.
//   Was self ??0CCombatAbilityBlockDefBase@@QAE@JJ@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00453E2D, length 36 bytes.
// Callees: CSubDefClassBase::CSubDefClassBase @ 0x0044C0C0 (vtable 0x01231D54; manifest label propagated),
// CCombatAbilityBlockingData::CCombatAbilityBlockingData(ECombatAbilityInterfaceType, EWeaponClass)
// @ 0x00453DE0 (it builds CCombatAbilityData(type), 120-degree
// block angle, the two flags, the weapon-class set and stores the class at +0x2c).
// PDB: CCombatAbilityBlockDefBase = 0x5c bytes, `CombatAbility` at +0x28; retail CCombatAbilityBlockingData
// is 0x30 bytes (its std::set is 12 bytes, 4 less than Ego_r). Both arguments are pass-through
// pushes (`push dword ptr [esp+n]`), so the TU is size-optimised
// (`#pragma optimize("s", on)`). Vtable 0x01232E04.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CCOMBATABILITYBLOCKINGDATA
#define FABLE_RETAIL_CCOMBATABILITYBLOCKINGDATA_COMPGEN_DTOR
#define FABLE_RETAIL_CCOMBATABILITYBLOCKDEFBASE_TRANSFER
#define FABLE_RETAIL_CCOMBATABILITYBLOCKDEFBASE_CTOR
#include "engine/CDefString.h"
#include "engine/CSubDefClassBase.h"
#pragma optimize("s", on)   // before the next header: the deleting destructor 0x0044C45E of CCombatAbilityData ends in `pop ecx` too
#include "engine/CCombatAbilityBlockDefBase.h"

CCombatAbilityBlockDefBase::CCombatAbilityBlockDefBase(ECombatAbilityInterfaceType interfaceType, EWeaponClass weaponClass)
    : CSubDefClassBase()
    , CombatAbility(interfaceType, weaponClass)
{
}

namespace {
// Fidelity: scaffolding, not retail: an explicit call makes VC7.1 emit the implicit destructor 0x00453E51, which the deleting destructor 0x004549CE then calls as in retail. Never called.
#pragma inline_depth(0)
void DestroyOne(CCombatAbilityBlockDefBase& def) { def.CCombatAbilityBlockDefBase::~CCombatAbilityBlockDefBase(); }
#pragma inline_depth()
}
