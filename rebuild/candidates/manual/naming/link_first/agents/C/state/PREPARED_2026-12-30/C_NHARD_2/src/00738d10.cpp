// std::multimap<ECombatAbilityDataType, pair<CCountedPointer<CCombatAbilityData>, CCombatAbility> >: the tree's lower_bound(key) -- the first node whose key is not less than key (CTCCombat::CombatAbilities)
// Leaf: ?lower_bound@?$_Rb_tree@W4ECombatAbilityDataType@@U?$pair@$$CBW4ECombatAbilityDataType@@U?$pair@V?$CCountedPointer@VCCombatAbilityData@@@@VCCombatAbility@@@std@@@std@@U?$_Select1st@U?$pair@$$CBW4ECombatAbilityDataType@@U?$pair@V?$CCountedPointer@VCCombatAbilityData@@@@VCCombatAbility@@@std@@@std@@@3@U?$less@W4ECombatAbilityDataType@@@3@V?$allocator@U?$pair@$$CBW4ECombatAbilityDataType@@U?$pair@V?$CCountedPointer@VCCombatAbilityData@@@@VCCombatAbility@@@std@@@std@@@3@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBW4ECombatAbilityDataType@@U?$pair@V?$CCountedPointer@VCCombatAbilityData@@@@VCCombatAbility@@@std@@@std@@U?$_Nonconst_traits@U?$pair@$$CBW4ECombatAbilityDataType@@U?$pair@V?$CCountedPointer@VCCombatAbilityData@@@@VCCombatAbility@@@std@@@std@@@2@@2@ABW4ECombatAbilityDataType@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00738D10, 43 bytes.
// Name: the tree is CTCCombat::CombatAbilities (Ego_r.pdb); the callers are the four ResetBlockPercentageChance<T> of CTCCombat (0x007390B6, 0x007391C6, 0x007392D6, 0x007393E6).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTCCOMBAT
#define FABLE_RETAIL_CCOMBATABILITY
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CCOUNTEDPOINTER
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CTCCombat.h"

typedef std::pair<const ECombatAbilityDataType, std::pair<CCountedPointer<CCombatAbilityData>, CCombatAbility> > CombatAbilityValue;
typedef std::_Rb_tree<ECombatAbilityDataType, CombatAbilityValue, std::_Select1st<CombatAbilityValue>, std::less<ECombatAbilityDataType>, std::allocator<CombatAbilityValue> > CombatAbilityTree;
template CombatAbilityTree::iterator CombatAbilityTree::lower_bound(const ECombatAbilityDataType&);
