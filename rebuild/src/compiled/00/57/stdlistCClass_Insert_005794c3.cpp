// std::list<long>::_M_insert_dispatch(position, first, last, __false_type) -- STLport 4.6: insert a copy of each element of a range
// Leaf: ??$_M_insert_dispatch@U?$_List_iterator@JU?$_Const_traits@J@std@@@std@@@?$list@JV?$allocator@J@std@@@std@@QAEXU?$_List_iterator@JU?$_Nonconst_traits@J@std@@@1@U?$_List_iterator@JU?$_Const_traits@J@std@@@1@1ABU__false_type@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005794C3, 48 bytes, `ret 10h`, compiled for size. Same body as 0x0053CAA0.
// Identity: it calls insert 0x0042AB33 (landed as list<long>::insert); its callers are 0x00706C53 (the copy of the list<long> that
//   CTCHeroAttachableAppearanceModifiers::GetAppearanceModifierListWithCoversBodyAreaFlags returns; that function's PDB name holds the type) and
//   0x0057979B (list<long>::insert of a range). Until 2026-12-24 this row carried the stand-in name std::list<CClass*>::_Insert.
// The body is stlport/fable_containers.h's; the explicit instantiation emits it as its own COMDAT.
#define FABLE_RETAIL_STLP_LIST_INSERT_OUTOFLINE
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
// A template member takes the state at the end of the file.
#pragma optimize("s", on)
typedef std::list<long> TList;
template void TList::_M_insert_dispatch<TList::const_iterator>(TList::iterator, TList::const_iterator, TList::const_iterator, const std::__false_type&);
