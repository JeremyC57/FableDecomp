// CMeleeCombatAbilityDef::CMeleeCombatAbilityDef() -- the base, the class table, two flourish names of -1, the empty vector ValidWeaponClasses and the stat package
// Leaf: ??0CMeleeCombatAbilityDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00458C19, 45 bytes, thiscall, plain `ret`, returns this.
// Name: Ego_r.pdb and FableWin.pdb. The class table 0x01234D5C (RTTI .?AVCMeleeCombatAbilityDef@@) that it stores proves the class.
// Callees: CParentDefClassBase() 0x00430370 and map<EHeroTrainableStatType, long>() 0x0045324F: the constructor of CHeroAbilityStatPackage around the map is expanded.
// The class records of Ego_r.pdb and FableWin.pdb mark the default constructor compiler-generated: it is not declared, and VC7.1 makes the whole body.
// Model: the shared engine/CMeleeCombatAbilityDef.h; the class table has the 25 slots of Fable.exe.
// CDefString is included above the size setting: VC7.1 compiles an inline function's separate copy under the setting where it is defined, and Fable.exe has ??0CDefString
//   0x0042D9D0 with 9 bytes.
#define FABLE_RETAIL_CDRAWABILITYBUTTONS_WEAPONABILITIES_PASS27   // the complete class
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_FLASH_MAP_CTOR_DECL_PASS30   // the map constructor 0x0045324F is called
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#include "engine/CDefString.h"
#pragma optimize("s", on)   // this module is compiled for size
#include "engine/CMeleeCombatAbilityDef.h"

namespace {
void ConstructOne(CMeleeCombatAbilityDef* definition) { definition->CMeleeCombatAbilityDef::CMeleeCombatAbilityDef(); }
}
