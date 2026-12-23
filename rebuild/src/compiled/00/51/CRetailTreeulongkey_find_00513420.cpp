// Leaf: ??$find@PAVCThingBuilding@@@?$_Rb_tree@PAVCThingBuilding@@U?$pair@QAVCThingBuilding@@V?$list@PAVCThingAICreature@@V?$allocator@PAVCThingAICreature@@@std@@@std@@@std@@U?$_Select1st@U?$pair@QAVCThingBuilding@@V?$list@PAVCThingAICreature@@V?$allocator@PAVCThingAICreature@@@std@@@std@@@std@@@3@U?$less@PAVCThingBuilding@@@3@V?$allocator@U?$pair@QAVCThingBuilding@@V?$list@PAVCThingAICreature@@V?$allocator@PAVCThingAICreature@@@std@@@std@@@std@@@3@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@QAVCThingBuilding@@V?$list@PAVCThingAICreature@@V?$allocator@PAVCThingAICreature@@@std@@@std@@@std@@U?$_Nonconst_traits@U?$pair@QAVCThingBuilding@@V?$list@PAVCThingAICreature@@V?$allocator@PAVCThingAICreature@@@std@@@std@@@std@@@2@@1@ABQAVCThingBuilding@@@Z
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
class CThingBuilding;
class CThingAICreature;
typedef std::pair<CThingBuilding* const, std::list<CThingAICreature*> > CBuildingValue;
typedef std::_Rb_tree<CThingBuilding*, CBuildingValue, std::_Select1st<CBuildingValue>, std::less<CThingBuilding*>, std::allocator<CBuildingValue> > CBuildingTree;
template CBuildingTree::iterator CBuildingTree::find<CThingBuilding*>(CThingBuilding* const&);
