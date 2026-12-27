// CMeleeCombatAbilityDef::operator=(const CMeleeCombatAbilityDef&) -- the memberwise assignment, in the order of the members
// Leaf: ??4CMeleeCombatAbilityDef@@QAEAAV0@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00462451, 117 bytes, thiscall, `ret 4`, returns this.
// Name: Ego_r.pdb and FableWin.pdb. Its only reference is the jump of Copy 0x0046244C.
// Callees: CParentDefClassBase::operator= 0x00431ED0, vector<EWeaponClass>::operator= 0x004624C6 (ValidWeaponClasses), the tree assignment of
//   map<EHeroTrainableStatType, long> 0x004621E9 (StatsNeeded; the assignment of CHeroAbilityStatPackage around it is expanded).
// The class records of Ego_r.pdb and FableWin.pdb mark the assignment compiler-generated: it is not declared, and VC7.1 makes the whole body.
// Model: the shared engine/CMeleeCombatAbilityDef.h, compiled for size.
#define FABLE_RETAIL_CDRAWABILITYBUTTONS_WEAPONABILITIES_PASS27   // the complete class
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#include "engine/CDefString.h"
#pragma optimize("s", on)   // this module is compiled for size
#include "engine/CMeleeCombatAbilityDef.h"

namespace {
void AssignOne(CMeleeCombatAbilityDef& to, const CMeleeCombatAbilityDef& from) { to = from; }
}
