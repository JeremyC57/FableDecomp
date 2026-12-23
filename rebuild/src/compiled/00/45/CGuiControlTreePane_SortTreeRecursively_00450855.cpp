// std::_List_base<COpinionTransientOffset, std::allocator<COpinionTransientOffset> >::clear() -- STLport 4.6: free every node, then link the head node to itself
// Leaf: ?clear@?$_List_base@VCOpinionTransientOffset@@V?$allocator@VCOpinionTransientOffset@@@std@@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00450855, 39 bytes, compiled for size.
// Identity: called by ~_List_base 0x00450DAB, which already binds this name, and by TransferBinaryIn 0x00479369. Was
//   CGuiControlTreePane_SortTreeRecursively (propagated label).
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_SERIALISE
#define FABLE_RETAIL_COPINIONTRANSIENTOFFSET_BINARY
#define FABLE_RETAIL_COPINIONTRANSIENTOFFSET_COPY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
#include "engine/CTCCreatureOpinionOfHero.h"   // COpinionTransientOffset
#pragma optimize("s", on)
template void std::_List_base<COpinionTransientOffset, std::allocator<COpinionTransientOffset> >::clear();
