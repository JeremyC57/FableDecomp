// std::_List_base<CIntelligentPointer<const CThing> >::_List_base(const allocator&) -- STLport 4.6: allocate the head node and link it to itself
// Leaf: ??0?$_List_base@V?$CIntelligentPointer@$$CBVCThing@@@@V?$allocator@V?$CIntelligentPointer@$$CBVCThing@@@@@std@@@std@@QAE@ABV?$allocator@V?$CIntelligentPointer@$$CBVCThing@@@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00655AD8, 27 bytes.
// Callee: malloc 0x00BFEA0E. The allocator argument (edx is not used, one stack argument) is not read. Unit in size mode.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_POINTEE_OPAQUE
#include "engine/CIntelligentPointer.h"
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
class CThing;
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
template std::_List_base<CIntelligentPointer<const CThing>, std::allocator<CIntelligentPointer<const CThing> > >::_List_base(const std::allocator<CIntelligentPointer<const CThing> >&);
