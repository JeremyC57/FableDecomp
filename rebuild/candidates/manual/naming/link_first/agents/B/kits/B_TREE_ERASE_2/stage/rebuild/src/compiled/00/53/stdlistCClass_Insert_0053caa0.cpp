// std::list<pair<long, long> >::_M_insert_dispatch(position, first, last, __false_type) -- STLport 4.6: insert a copy of each element of a range
// Leaf: ??$_M_insert_dispatch@U?$_List_iterator@U?$pair@JJ@std@@U?$_Const_traits@U?$pair@JJ@std@@@2@@std@@@?$list@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@std@@QAEXU?$_List_iterator@U?$pair@JJ@std@@U?$_Nonconst_traits@U?$pair@JJ@std@@@2@@1@U?$_List_iterator@U?$pair@JJ@std@@U?$_Const_traits@U?$pair@JJ@std@@@2@@1@1ABU__false_type@1@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0053CAA0, 48 bytes, compiled for size.
// Identity (best evidence, one source): it calls insert 0x0053CA7B, which landed 0x0053852B binds with pair<long, long>; its caller 0x0053CB02 serves the copy constructor 0x0053CB20 of list<pair<long, long> >.
//   No PDB name set lists STLport instances. Was the stand-in ??$_Insert@V?$CListIterator@PAVCClass@@@@@?$CList@PAVCClass@@@@QAEXV?$CListIterator@PAVCClass@@@@00Uinput_iterator_tag@std@@@Z.
// The body is stlport/fable_containers.h's; the explicit instantiation emits it as its own COMDAT.
#define FABLE_RETAIL_STLP_LIST_INSERT_OUTOFLINE
#include "stlport/fable_containers.h"
// The size pragma follows the includes, as in the landed siblings: a template member takes the state at the end of the file.
#pragma optimize("s", on)
typedef std::list<std::pair<long, long> > TList;
template void TList::_M_insert_dispatch<TList::const_iterator>(TList::iterator, TList::const_iterator, TList::const_iterator, const std::__false_type&);
