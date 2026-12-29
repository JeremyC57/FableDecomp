// protected: std::_List_node<CIntelligentPointer<CThingBuilding>>* std::list<CIntelligentPointer<CThingBuilding>>::_M_create_node(const CIntelligentPointer<CThingBuilding>&) -- STLport 4.6 _list.h: allocate a node (16 bytes) and copy-construct the value at +8
// Leaf: ?_M_create_node@?$list@V?$CIntelligentPointer@VCThingBuilding@@@@V?$allocator@V?$CIntelligentPointer@VCThingBuilding@@@@@std@@@std@@IAEPAU?$_List_node@V?$CIntelligentPointer@VCThingBuilding@@@@@2@ABV?$CIntelligentPointer@VCThingBuilding@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0065F317, 33 bytes. Callees: malloc 0x00BFEA0E, CIntelligentPointer<CThingBuilding>'s copy constructor 0x0065D7D6.
// Name: the STLport 4.6 form of this body on its real element types (no PDB name set lists this instance).
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_OUTOFLINE
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
class CThingBuilding;
#pragma optimize("s", on)
template std::_List_node<CIntelligentPointer<CThingBuilding> >* std::list<CIntelligentPointer<CThingBuilding>, std::allocator<CIntelligentPointer<CThingBuilding> > >::_M_create_node(const CIntelligentPointer<CThingBuilding>&);
