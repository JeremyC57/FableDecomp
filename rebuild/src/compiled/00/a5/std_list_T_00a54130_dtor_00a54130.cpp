// std::_List_base<CIntelligentPointer<C3DAnimation2> >::~_List_base() -- clear the nodes (out-of-line clear 0x00A53300), then free the header node
// Leaf: ??1?$_List_base@V?$CIntelligentPointer@VC3DAnimation2@@@@V?$allocator@V?$CIntelligentPointer@VC3DAnimation2@@@@@std@@@std@@QAE@XZ
// Identity: 23 bytes of code, `mov esi,ecx ; call clear ; if (header) free(header)`; the list is the one of clear 0x00A53300. 0x00A544C0 is ~list() of the same list with the same code.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A54130, 25 bytes.

#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "stlport/fable_containers.h"
class C3DAnimation2;
template std::_List_base<CIntelligentPointer<C3DAnimation2>, std::allocator<CIntelligentPointer<C3DAnimation2> > >::~_List_base();
