// __thiscall std::map<enum ECombatAbilityDataType, struct std::pair<class CCountedPointer<class CCombatAbilityData>, class CCombatAbility>, struct std::less<enum ECombatAbilityDataType>, class std::allocator<struct std::pair<enum ECombatAbilityDataType const, struct std::pair<class CCountedPointer<class CCombatAbilityData>, class CCombatAbility>>>>::~map<enum ECombatAbilityDataType, struct std::pair<class CCountedPointer<class CCombatAbilityData>, class CCombatAbility>, struct std::less<enum ECombatAbilityDataType>, class std::allocator<struct std::pair<enum ECombatAbilityDataType const, struct std::pair<class CCountedPointer<class CCombatAbilityData>, class CCombatAbility>>>>(void)
// Leaf: ??1?$map@W4ECombatAbilityDataType@@U?$pair@V?$CCountedPointer@VCCombatAbilityData@@@@VCCombatAbility@@@std@@U?$less@W4ECombatAbilityDataType@@@3@V?$allocator@U?$pair@$$CBW4ECombatAbilityDataType@@U?$pair@V?$CCountedPointer@VCCombatAbilityData@@@@VCCombatAbility@@@std@@@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00739AB0
// Name: calls the landed _M_erase of this tree at 00738eb0.
//   STLport members are in no PDB name set: descriptive, basis one-source:callee-tree 0x00738EB0 + pair order. Was ??1CRetailTree_erase00738eb0@@QAE@XZ.
// The body is stlport/fable_map.h's; _M_erase stays declared only, 0x00738EB0 has its own row.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_FORCEINLINE_DTOR
#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#include "stlport/fable_map.h"
#include "engine/ECombatAbilityDataType.h"
#include "engine/CCountedPointer.h"
#include "engine/CCombatAbility.h"
class CCombatAbilityData;

template std::map<ECombatAbilityDataType, std::pair<CCountedPointer<CCombatAbilityData >, CCombatAbility >, std::less<ECombatAbilityDataType >, std::allocator<std::pair<ECombatAbilityDataType const, std::pair<CCountedPointer<CCombatAbilityData >, CCombatAbility > > > >::~map();
