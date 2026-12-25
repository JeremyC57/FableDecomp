// Leaf: ?push_back@?$list@V?$CIntelligentPointer@VCThingTrackNode@@@@V?$allocator@V?$CIntelligentPointer@VCThingTrackNode@@@@@std@@@std@@QAEXABV?$CIntelligentPointer@VCThingTrackNode@@@@@Z
// Body: the shared STLport template, explicit instantiation (form of the landed row 0x0057955A of the same function)
#pragma optimize("s",on)
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_OUTOFLINE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_INSERT_OUTOFLINE
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
class CThingTrackNode;
template void std::list<CIntelligentPointer<CThingTrackNode>, std::allocator<CIntelligentPointer<CThingTrackNode> > >::push_back(CIntelligentPointer<CThingTrackNode> const&);
