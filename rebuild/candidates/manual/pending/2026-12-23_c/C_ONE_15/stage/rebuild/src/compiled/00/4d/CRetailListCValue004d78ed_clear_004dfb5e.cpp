// Leaf: ?clear@?$_List_base@V?$CCountedPointer@VCEventBase@NEntityEvents@@@@V?$allocator@V?$CCountedPointer@VCEventBase@NEntityEvents@@@@@std@@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DFB5E.
// Form: as row 0x005F8B7D (the same template function), the types as in row 0x00810E50, shared headers.
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_LIST
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
namespace NEntityEvents {
class CEventBase;
}
#pragma optimize("s", on)
template void std::_List_base<CCountedPointer<NEntityEvents::CEventBase>, std::allocator<CCountedPointer<NEntityEvents::CEventBase> > >::clear();
