// std::_List_base<CIntelligentPointer<const CThing>>::~_List_base() -- STLport 4.6 _list.h: clear() (out of line), then free the sentinel node
// Leaf: ??1?$_List_base@V?$CIntelligentPointer@$$CBVCThing@@@@V?$allocator@V?$CIntelligentPointer@$$CBVCThing@@@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0043FCD0, 25 bytes, plain `ret`: `call 0x0043F230` (clear) then the allocator's
//   deallocate(_M_node._M_data, 1) = `if (p) free(p)` (0x00BFEA14).
// PRIORITY def24 (DEF24, BRIEF_DEF24 scope 3, 0x0043F230's binder): was the made-up `CActiveFile_OnReadFinished` over a row-local CActiveFile
//   struct calling the made-up `CActiveFile_Helper_0043f230`; now the explicit instantiation of the shared stlport/fable_containers.h
//   ~_List_base for the CIntelligentPointer<const CThing> list, its clear() declared only (FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE, as the
//   landed 0x00441C20), so the call stays out of line and binds 0x0043F230's self.
#include "fable_compiler.h"
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
class CThing;
template std::_List_base<CIntelligentPointer<const CThing>, std::allocator<CIntelligentPointer<const CThing> > >::~_List_base();
