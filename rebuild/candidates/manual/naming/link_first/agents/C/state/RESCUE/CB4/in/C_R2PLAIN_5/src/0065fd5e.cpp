// Leaf: ?insert@?$list@V?$CCountedPointer@VCVillageTaskPatrol@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskPatrol@@@@@std@@@std@@QAE?AU?$_List_iterator@V?$CCountedPointer@VCVillageTaskPatrol@@@@U?$_Nonconst_traits@V?$CCountedPointer@VCVillageTaskPatrol@@@@@std@@@2@U32@ABV?$CCountedPointer@VCVillageTaskPatrol@@@@@Z
// Body: the shared STLport template, explicit instantiation (form of the landed row 0x0065FDCD of the same function)
#define FABLE_RETAIL_CVILLAGETASKCARRYCRATE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_INSERT_OUTOFLINE
#define FABLE_RETAIL_STLP_LIST_CREATE_NODE_NOINLINE
#include "engine/CThing.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#pragma optimize("s", on)
class CVillageTaskPatrol;
template std::_List_iterator<CCountedPointer<CVillageTaskPatrol>, std::_Nonconst_traits<CCountedPointer<CVillageTaskPatrol> > > std::list<CCountedPointer<CVillageTaskPatrol>, std::allocator<CCountedPointer<CVillageTaskPatrol> > >::insert(std::_List_iterator<CCountedPointer<CVillageTaskPatrol>, std::_Nonconst_traits<CCountedPointer<CVillageTaskPatrol> > >, CCountedPointer<CVillageTaskPatrol> const&);
