"""gd6.py : GetDef kit, part 6 (view4): names of the range inserts 00513b60 (list<CThingAICreature*>), 005794c3, 00579786 (list<long>)"""
import os
V=os.environ['L']+'/view4/draft/'
X='U?$_List_iterator@%sU?$_%s_traits@%s@std@@@'
def disp(T): 
    c='U?$_List_iterator@%sU?$_Const_traits@%s@std@@@std@@'%(T,T); n='U?$_List_iterator@%sU?$_Nonconst_traits@%s@std@@@1@'%(T,T); c1='U?$_List_iterator@%sU?$_Const_traits@%s@std@@@1@'%(T,T)
    return c,n,c1
def leafd(T): c,n,c1=disp(T); return '??$_M_insert_dispatch@%s@?$list@%sV?$allocator@%s@std@@@std@@QAEX%s%s1ABU__false_type@1@@Z'%(c,T,T,n,c1)
def leafi(T): c,n,c1=disp(T); return '??$insert@%s@?$list@%sV?$allocator@%s@std@@@std@@QAEX%s%s1@Z'%(c,T,T,n,c1)
A='PAVCThingAICreature@@'
R={
'00513b60':('''// std::list<CThingAICreature*>::_M_insert_dispatch(position, first, last, __false_type) -- STLport 4.6: insert a copy of each element of a range
// Leaf: %s
// Retail: Fable.exe (TLC, VC7.1) @ 0x00513B60, 66 bytes, `ret 10h` (thiscall; `this` is never read: the node allocator is empty).
// Identity: every caller serves list<CThingAICreature*>: 0x00514E18 (its insert(position, first, last)), 0x00515E83 (its copy constructor
//   0x00515E50, landed with this callee spelling), 0x005175CC, 0x00517EDF, 0x0051C00D. The two callers with a list<long> (0x00706C53,
//   0x0057979B) call 0x005794C3. Until 2026-12-24 this row carried the list<long> instance's name.
// Callee: malloc 0x00BFEA0E (node allocate(1)); insert and _M_create_node are expanded.
// The body is stlport/fable_containers.h's; the explicit instantiation emits it as its own COMDAT.
'''%leafd(A),'''class CThingAICreature;
typedef std::list<CThingAICreature*> TList;
template void TList::_M_insert_dispatch<TList::const_iterator>(TList::iterator, TList::const_iterator, TList::const_iterator, const std::__false_type&);
''',''),
'005794c3':('''// std::list<long>::_M_insert_dispatch(position, first, last, __false_type) -- STLport 4.6: insert a copy of each element of a range
// Leaf: %s
// Retail: Fable.exe (TLC, VC7.1) @ 0x005794C3, 48 bytes, `ret 10h`, compiled for size. Same body as 0x0053CAA0.
// Identity: it calls insert 0x0042AB33 (landed as list<long>::insert); its callers are 0x00706C53 (the copy of the list<long> that
//   CTCHeroAttachableAppearanceModifiers::GetAppearanceModifierListWithCoversBodyAreaFlags returns; that function's PDB name holds the type) and
//   0x0057979B (list<long>::insert of a range). Until 2026-12-24 this row carried the stand-in name std::list<CClass*>::_Insert.
// The body is stlport/fable_containers.h's; the explicit instantiation emits it as its own COMDAT.
'''%leafd('J'),'''typedef std::list<long> TList;
template void TList::_M_insert_dispatch<TList::const_iterator>(TList::iterator, TList::const_iterator, TList::const_iterator, const std::__false_type&);
''','#pragma optimize("s", on)\n'),
'00579786':('''// std::list<long>::insert(position, first, last) -- STLport 4.6: the range insert, forwards to _M_insert_dispatch with a __false_type tag
// Leaf: %s
// Retail: Fable.exe (TLC, VC7.1) @ 0x00579786, 30 bytes, `ret 0Ch`, compiled for size.
// Callee: list<long>::_M_insert_dispatch 0x005794C3 (the tag temporary is homed in a dead argument byte).
// The body is stlport/fable_containers.h's; the explicit instantiation emits it as its own COMDAT.
'''%leafi('J'),'''typedef std::list<long> TList;
template void TList::insert<TList::const_iterator>(TList::iterator, TList::const_iterator, TList::const_iterator);
''','#pragma optimize("s", on)\n')}
for a,(h,b,t) in R.items():
    open(V+a+'.cpp','w').write(h+('#define FABLE_RETAIL_STLP_LIST_INSERT_OUTOFLINE\n' if t else '')+('#define FABLE_RETAIL_STLP_LIST_INSERT_DISPATCH_NOINLINE\n' if a=='00579786' else '')+'#define FABLE_RETAIL_STLP_LIST\n#include "stlport/fable_containers.h"\n'+('// A template member takes the state at the end of the file.\n'+t if t else '')+b)
