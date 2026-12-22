// std::_List_base<CIntelligentPointer<CThingBuilding> >::_List_base(const allocator&) -- allocate the head node and link it to itself
// Leaf: ??0?$_List_base@V?$CIntelligentPointer@VCThingBuilding@@@@V?$allocator@V?$CIntelligentPointer@VCThingBuilding@@@@@std@@@std@@QAE@ABV?$allocator@V?$CIntelligentPointer@VCThingBuilding@@@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0065F1AD.
// Identity: CTCVillage::CTCVillage 0x0065B400 constructs its member VillageBuildings (Ego_r.pdb std::list<CIntelligentPointer<CThingBuilding> >) through this call; the member order separates
//   the ten byte-identical constructors. STLport 4.6 _list.h spelling, form of the landed 0x0053C94A.
// Callee: malloc 0x00BFEA0E. Was the propagated label DoublyLinkedList_InitializeEmpty.
#pragma optimize("s", on)
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
class CThingBuilding;
template std::_List_base<CIntelligentPointer<CThingBuilding>, std::allocator<CIntelligentPointer<CThingBuilding> > >::_List_base(const std::allocator<CIntelligentPointer<CThingBuilding> >&);
