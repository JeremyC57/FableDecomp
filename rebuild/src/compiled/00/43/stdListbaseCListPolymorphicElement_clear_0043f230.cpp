// std::_List_base<CIntelligentPointer<const CThing>>::clear() -- STLport 4.6 _list.c clear(): destroy every node's intelligent pointer
//   (virtual destructor through the element vtable, slot 0 with flags 0) and free the node, then relink the sentinel to itself
// Leaf: ?clear@?$_List_base@V?$CIntelligentPointer@$$CBVCThing@@@@V?$allocator@V?$CIntelligentPointer@$$CBVCThing@@@@@std@@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0043F230, 58 bytes, plain `ret` (/O2: `lea ecx,[ecx+0]` loop-head pad). Callers 0x0043FCD3,
//   0x004406A3, 0x00441C29 (~CDrawPerceivers, the landed row that already spells this call), 0x004AC817 (~COpinionReactionManager's
//   opinion-source list, DEF18: its ~_List_base inlined around this out-of-line clear).
// PRIORITY def24 (DEF24, BRIEF_DEF24 scope 3): was a row-local `_List_base<CListPolymorphicElement>` stand-in (made-up element class) with the
//   self ?clear@?$_List_base@VCListPolymorphicElement@@@std@@QAEXXZ; now the explicit instantiation of the shared stlport/fable_containers.h
//   clear() for the CIntelligentPointer<const CThing> list (engine/CIntelligentPointer.h, CBaseIntelligentPointer's virtual destructor),
//   the spelling the 0x00441C20 line binds here (as 0x004855A3 for the CList* list).
#include "fable_compiler.h"
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
class CThing;
template void std::_List_base<CIntelligentPointer<const CThing>, std::allocator<CIntelligentPointer<const CThing> > >::clear();
