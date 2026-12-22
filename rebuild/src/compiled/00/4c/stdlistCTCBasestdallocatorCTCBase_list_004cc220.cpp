// std::_List_base<CTCBase*, std::allocator<CTCBase*> >::~_List_base() -- STLport 4.6: clear the list and free the header node
// Leaf: ??1?$_List_base@PAVCTCBase@@V?$allocator@PAVCTCBase@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004CC220, 62 bytes, compiled for size.
// Identity (best evidence, one source): its caller 0x01229260 is the atexit destructor of CTCBase::GlobalUpdateTCs, a list<CTCBase*>; the body is the base destructor (clear and free).
//   No PDB name set lists STLport instances. Was the stand-in ?SortTreeRecursively_00436900@@YIXPAUTreeList@@@Z.
// The body is stlport/fable_containers.h's; the explicit instantiation emits it as its own COMDAT.
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
class CTCBase;
template std::_List_base<CTCBase*, std::allocator<CTCBase*> >::~_List_base();
