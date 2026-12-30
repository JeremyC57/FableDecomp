// public: std::_List_iterator<CIntelligentPointer<CThingBuilding>, std::_Nonconst_traits<CIntelligentPointer<CThingBuilding>>> __thiscall std::list<CIntelligentPointer<CThingBuilding>, std::allocator<CIntelligentPointer<CThingBuilding>>>::insert(std::_List_iterator<CIntelligentPointer<CThingBuilding>,
// Leaf: ?insert@?$list@V?$CIntelligentPointer@VCThingBuilding@@@@V?$allocator@V?$CIntelligentPointer@VCThingBuilding@@@@@std@@@std@@QAE?AU?$_List_iterator@V?$CIntelligentPointer@VCThingBuilding@@@@U?$_Nonconst_traits@V?$CIntelligentPointer@VCThingBuilding@@@@@std@@@2@U32@ABV?$CIntelligentPointer@VCThingBuilding@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0065FCCA.
// Name: the STLport 4.6 form of this body on its real element types (no PDB name set lists this instance).
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTHINGBUILDING_SPEED_DELETE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_OUTOFLINE
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
class CThingBuilding;
#pragma optimize("s", on)
template std::_List_iterator<CIntelligentPointer<CThingBuilding>, std::_Nonconst_traits<CIntelligentPointer<CThingBuilding> > > std::list<CIntelligentPointer<CThingBuilding>, std::allocator<CIntelligentPointer<CThingBuilding> > >::insert(std::_List_iterator<CIntelligentPointer<CThingBuilding>, std::_Nonconst_traits<CIntelligentPointer<CThingBuilding> > >, CIntelligentPointer<CThingBuilding> const &);
