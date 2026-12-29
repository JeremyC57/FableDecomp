// std::list<CIntelligentPointer<C3DAnimation2> >::~list() -- STLport list destructor with ~_List_base expanded in it: clear() out of line (0x00A53300), then free the header node
// Leaf: ??1?$list@V?$CIntelligentPointer@VC3DAnimation2@@@@V?$allocator@V?$CIntelligentPointer@VC3DAnimation2@@@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A544C0, 25 bytes, thiscall, plain `ret`.
// Identity: the same code and the same clear callee 0x00A53300 as 0x00A54130, which is ~_List_base of this list; retail keeps both, so they are two
//   functions, as with the pair 0x004B8940 / 0x004B96F0. The body is the shared header's ordinary `~list() { }`.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "stlport/fable_containers.h"
class C3DAnimation2;
template std::list<CIntelligentPointer<C3DAnimation2>, std::allocator<CIntelligentPointer<C3DAnimation2> > >::~list();
