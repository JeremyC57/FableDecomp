#define FABLE_RETAIL_STLP_DECAL_HEAP
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CVectorMap.h"
class CNavConnectorNode;
template void std::__adjust_heap(std::pair<long,CCountedPointer<CNavConnectorNode> >*,int,int,std::pair<long,CCountedPointer<CNavConnectorNode> >,CKeyPairCompareLess<long,CCountedPointer<CNavConnectorNode> >);
