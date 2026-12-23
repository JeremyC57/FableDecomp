// std::list<CClass*>::_M_insert_dispatch(iterator pos, const_iterator first, const_iterator last, const __false_type&) -- STLport 4.6 range insert: a copy of every element before pos
// Leaf: ??$_M_insert_dispatch@U?$_List_iterator@PAVCClass@@U?$_Const_traits@PAVCClass@@@std@@@std@@@?$list@PAVCClass@@V?$allocator@PAVCClass@@@std@@@std@@QAEXU?$_List_iterator@PAVCClass@@U?$_Nonconst_traits@PAVCClass@@@std@@@1@U?$_List_iterator@PAVCClass@@U?$_Const_traits@PAVCClass@@@std@@@1@1ABU__false_type@1@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A37800, 66 bytes, `ret 10h`. Callee: malloc 0x00BFEA0E.
// Callers: list<CClass*>::operator= 0x00A37940 and the CClassTypeInfo copy constructor 0x00A37B50.
#define FABLE_RETAIL_STLP_LIST_INSERT_DISPATCH_NOINLINE
#include "stlport/fable_containers.h"
class CClass;
typedef std::list<CClass*> TList;
template void TList::_M_insert_dispatch<TList::const_iterator>(TList::iterator, TList::const_iterator, TList::const_iterator, const std::__false_type&);
