// std::multimap::~multimap() -- STLport 4.6 container destructor: the member tree's destructor inline (_M_erase 0x00738EB0 on the root, header reset,
//   count zeroed, header node freed)
// Leaf: ??1?$multimap@W4ECombatAbilityDataType@@U?$pair@V?$CCountedPointer@VCCombatAbilityData@@@@VCCombatAbility@@@std@@U?$less@W4ECombatAbilityDataType@@@3@V?$allocator@U?$pair@$$CBW4ECombatAbilityDataType@@U?$pair@V?$CCountedPointer@VCCombatAbilityData@@@@VCCombatAbility@@@std@@@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00739AB0, 66 bytes; unreferenced (no call, jump or address in Fable.exe).
// Type: std::multimap<ECombatAbilityDataType, std::pair<CCountedPointer<CCombatAbilityData>, CCombatAbility>, std::less<ECombatAbilityDataType>,
//   std::allocator<std::pair<ECombatAbilityDataType const, std::pair<CCountedPointer<CCombatAbilityData>, CCombatAbility> > > >, the type of the
//   landed callee 0x00738EB0 (_M_erase).
// Name: FableWin.pdb, tc_combat.obj. Order: this body directly follows the container's constructor 0x00739A70; VC7.1 emits a container's constructor
//   and destructor together (ruling R-B1-2).
// A multimap, not a map: the constructor 0x00739A70 is multimap's.
// Was the stand-in ??1CRetailTree_erase00738eb0@@QAE@XZ, shared with 0x00739910.
#define FABLE_RETAIL_STLP_MULTIMAP_DTOR_DECL_ONLY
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

// Fidelity: STLport's multimap declares no destructor; the opt-in declares it and this empty body stands for the compiler's (as in 0x00AD6650).
template <class K, class V, class Compare, class A>
std::multimap<K, V, Compare, A>::~multimap()
{
}

template std::multimap<ECombatAbilityDataType, std::pair<CCountedPointer<CCombatAbilityData >, CCombatAbility >, std::less<ECombatAbilityDataType >, std::allocator<std::pair<ECombatAbilityDataType const, std::pair<CCountedPointer<CCombatAbilityData >, CCombatAbility > > > >::~multimap();
