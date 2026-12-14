// Leaf: ??$_M_insert_dispatch@U?$_List_iterator@V?$CCountedPointer@VCNavRegionConnection@@@@U?$_Const_traits@V?$CCountedPointer@VCNavRegionConnection@@@@@std@@@std@@@?$list@V?$CCountedPointer@VCNavRegionConnection@@@@V?$allocator@V?$CCountedPointer@VCNavRegionConnection@@@@@std@@@std@@QAEXU?$_List_iterator@V?$CCountedPointer@VCNavRegionConnection@@@@U?$_Nonconst_traits@V?$CCountedPointer@VCNavRegionConnection@@@@@std@@@1@U?$_List_iterator@V?$CCountedPointer@VCNavRegionConnection@@@@U?$_Const_traits@V?$CCountedPointer@VCNavRegionConnection@@@@@std@@@1@1ABU__false_type@1@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_STLP_LIST
#include "engine/CNavRegion.h"

typedef std::list<CCountedPointer<CNavRegionConnection> > Connections;
template void Connections::_M_insert_dispatch(Connections::iterator, Connections::const_iterator,
    Connections::const_iterator, const std::__false_type&);
