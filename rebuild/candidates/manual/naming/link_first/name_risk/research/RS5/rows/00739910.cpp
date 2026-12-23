// __thiscall std::_Rb_tree<enum ECombatAbilityDataType, struct std::pair<enum ECombatAbilityDataType const, struct std::pair<class CCountedPointer<class CCombatAbilityData>, class CCombatAbility>>, struct std::_Select1st<struct std::pair<enum ECombatAbilityDataType const, struct std::pair<class CCountedPointer<class CCombatAbilityData>, class CCombatAbility>>>, struct std::less<enum ECombatAbilityDataType>, class std::allocator<struct std::pair<enum ECombatAbilityDataType const, struct std::pair<class CCountedPointer<class CCombatAbilityData>, class CCombatAbility>>>>::~_Rb_tree<enum ECombatAbilityDataType, struct std::pair<enum ECombatAbilityDataType const, struct std::pair<class CCountedPointer<class CCombatAbilityData>, class CCombatAbility>>, struct std::_Select1st<struct std::pair<enum ECombatAbilityDataType const, struct std::pair<class CCountedPointer<class CCombatAbilityData>, class CCombatAbility>>>, struct std::less<enum ECombatAbilityDataType>, class std::allocator<struct std::pair<enum ECombatAbilityDataType const, struct std::pair<class CCountedPointer<class CCombatAbilityData>, class CCombatAbility>>>>(void)
// Leaf: ??1?$_Rb_tree@W4ECombatAbilityDataType@@U?$pair@$$CBW4ECombatAbilityDataType@@U?$pair@V?$CCountedPointer@VCCombatAbilityData@@@@VCCombatAbility@@@std@@@std@@U?$_Select1st@U?$pair@$$CBW4ECombatAbilityDataType@@U?$pair@V?$CCountedPointer@VCCombatAbilityData@@@@VCCombatAbility@@@std@@@std@@@3@U?$less@W4ECombatAbilityDataType@@@3@V?$allocator@U?$pair@$$CBW4ECombatAbilityDataType@@U?$pair@V?$CCountedPointer@VCCombatAbilityData@@@@VCCombatAbility@@@std@@@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00739910
// Name: calls the landed _M_erase of this tree at 00738eb0.
//   STLport members are in no PDB name set: descriptive, basis one-source:callee-tree 0x00738EB0 + pair order. Was ??1CRetailTree_erase00738eb0@@QAE@XZ.
// The body is stlport/fable_map.h's; _M_erase stays declared only, 0x00738EB0 has its own row.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#include "stlport/fable_map.h"
#include "engine/ECombatAbilityDataType.h"
#include "engine/CCountedPointer.h"
#include "engine/CCombatAbility.h"
class CCombatAbilityData;

template std::_Rb_tree<ECombatAbilityDataType, std::pair<ECombatAbilityDataType const, std::pair<CCountedPointer<CCombatAbilityData >, CCombatAbility > >, std::_Select1st<std::pair<ECombatAbilityDataType const, std::pair<CCountedPointer<CCombatAbilityData >, CCombatAbility > > >, std::less<ECombatAbilityDataType >, std::allocator<std::pair<ECombatAbilityDataType const, std::pair<CCountedPointer<CCombatAbilityData >, CCombatAbility > > > >::~_Rb_tree();
