"""w12/d1.py : sort, heap and map rows of 12D"""
import sys; sys.path.insert(0,__file__.rsplit('/',1)[0]); from dlib import *
LEAF={l.split('\t')[0]:l.split('\t')[1].strip() for l in open(os.environ['N']+'/w/12D/selfs.tsv')}
def row(a,title,facts,sw,inc,inst):
    l=LEAF.get(a); out(a,'// '+title+'\n'+('// Leaf: %s\n'%l if l else '')+''.join('// %s\n'%x for x in facts)+''.join('#define %s\n'%x for x in sw)+''.join('#include "%s"\n'%x for x in inc)+inst)
PI='std::pair<unsigned __int64, NScript::CRuntimeScriptedEntityPersist::CPersistInfo>'
ELEM='Element: std::pair<unsigned __int64, NScript::CRuntimeScriptedEntityPersist::CPersistInfo>, 24 bytes; CPersistInfo is that of Ego_r.pdb (UID +0x00, PersistScript +0x08).'
WHY='The element type is fixed by the callers: the sort 0x00CBD370 of CRuntimeScriptedEntityPersist::PersistScripts and its __introsort_loop 0x00CBCA50. The PDBs were built with another STL and have no __%s.'
TY='typedef std::pair<unsigned __int64, NScript::CRuntimeScriptedEntityPersist::CPersistInfo> TEntry;\ntypedef CKeyPairCompareLess<unsigned __int64, NScript::CRuntimeScriptedEntityPersist::CPersistInfo> TCompare;\n'
PINC=['stlport/fable_containers.h','engine/CVectorMap.h','engine/CRuntimeScriptedEntityPersist.h']
CS=['FABLE_RETAIL_CCHARSTRING']
row('00cb93e0','std::__push_heap over (UID, persist info) pairs -- moves the hole up past every parent with a smaller UID and drops the value there',
 ['Retail: Fable.exe (TLC, VC7.1) @ 0x00CB93E0, 178 bytes, __fastcall (first ecx, holeIndex edx), `ret 20h`. Caller: __adjust_heap 0x00CB9FA0.',ELEM,WHY%'push_heap','Callees: CCharString::operator= 0x0099EFB0, ~CCharString 0x0099EAE0.'],
 ['FABLE_RETAIL_STLP_HEAP','FABLE_RETAIL_STLP_ASTAR_PUSHHEAP_PASS23','FABLE_RETAIL_STLP_ASTAR_REAL_PUSH_HEAP_PASS23']+CS,PINC,TY+'template void __fastcall std::__push_heap<TEntry*, int, TEntry, TCompare>(TEntry*, int, int, TEntry, TCompare);\n')
row('00cb9fa0','std::__adjust_heap over (UID, persist info) pairs -- moves the hole down to a leaf, then pushes the value up from there',
 ['Flags: /O2 /Oy /Gr','Retail: Fable.exe (TLC, VC7.1) @ 0x00CB9FA0, __fastcall (first ecx, holeIndex edx), `ret 20h`. Callers: __pop_heap 0x00CBA750, __make_heap 0x00CBAAB0.',ELEM,WHY%'adjust_heap','Callees: CCharString::operator= 0x0099EFB0, its copy constructor 0x0099EC30 and destructor 0x0099EAE0, __push_heap 0x00CB93E0.'],
 ['FABLE_RETAIL_STLP_HEAP','FABLE_RETAIL_STLP_ADJUST_HEAP_BODY']+CS,PINC,TY+'template void FABLE_FASTCALL std::__adjust_heap<TEntry*, int, TEntry, TCompare>(TEntry*, int, int, TEntry, TCompare);\n')
row('00cba750','std::__pop_heap over (UID, persist info) pairs -- *result = *first, then the value is sifted down from the root',
 ['Retail: Fable.exe (TLC, VC7.1) @ 0x00CBA750, 137 bytes, __fastcall (first ecx, last edx), `ret 24h`. Callers: __partial_sort 0x00CBBEB0, sort_heap 0x00CBB9D0.',ELEM,WHY%'pop_heap','Callees: CCharString::operator= 0x0099EFB0, its copy constructor 0x0099EC30 and destructor 0x0099EAE0, __adjust_heap 0x00CB9FA0.'],
 ['FABLE_RETAIL_STLP_HEAP']+CS,PINC,TY+'template void FABLE_FASTCALL std::__pop_heap<TEntry*, TEntry, TCompare, int>(TEntry*, TEntry*, TEntry*, TEntry, TCompare, int*);\n')
row('00cbb9d0','std::sort_heap over (UID, persist info) pairs -- pops the root to the back until one element is left',
 ['Retail: Fable.exe (TLC, VC7.1) @ 0x00CBB9D0, 135 bytes, __fastcall (first ecx, last edx), `ret 4`. Caller: __partial_sort 0x00CBBEB0.',ELEM,(WHY%'pop_heap').replace('no __pop_heap','no sort_heap of this form'),'Callees: CCharString copy constructor 0x0099EC30, __pop_heap 0x00CBA750.'],
 ['FABLE_RETAIL_STLP_HEAP','FABLE_RETAIL_STLP_SORT_HEAP_BODY']+CS,PINC,TY+'template void __fastcall std::sort_heap<TEntry*, TCompare>(TEntry*, TEntry*, TCompare);\n')
row('00cbbeb0','std::__partial_sort over (UID, persist info) pairs -- a heap of the first part, every smaller later pair popped in, then sorted',
 ['Retail: Fable.exe (TLC, VC7.1) @ 0x00CBBEB0, 123 bytes, __fastcall (first ecx, middle edx), `ret 0Ch`. Caller: __introsort_loop 0x00CBCA50.',ELEM,WHY%'partial_sort','Callees: __make_heap 0x00CBAAB0, CCharString copy constructor 0x0099EC30, __pop_heap 0x00CBA750, sort_heap 0x00CBB9D0.'],
 ['FABLE_RETAIL_STLP_PARTIAL_SORT_BODY','FABLE_RETAIL_STLP_PARTIAL_SORT_INLINE_MAKE_HEAP']+CS,PINC,TY+'template void __fastcall std::__partial_sort<TEntry*, TEntry, TCompare>(TEntry*, TEntry*, TEntry*, TEntry*, TCompare);\n')
AT='class CActiveEntityScriptBase;\n\ntypedef CCountedPointer<CActiveEntityScriptBase> TScript;\n'
AE=AT+'typedef std::pair<unsigned __int64, TScript> TEntry;\ntypedef CKeyPairCompareLess<unsigned __int64, TScript> TCompare;\n'
AINC=['stlport/fable_containers.h','engine/CCountedPointer.h','engine/CVectorMap.h']
AM='Map: CScriptBase::EntityScripts, CVectorMap<unsigned __int64, CCountedPointer<CActiveEntityScriptBase> > (Ego_r.pdb), 16-byte entries.'
row('00cbdef0','std::sort over the (UID, active entity script) pairs of CScriptBase::EntityScripts -- introsort to depth 2*lg(n), then the final insertion sort',
 ['Retail: Fable.exe (TLC, VC7.1) @ 0x00CBDEF0, 115 bytes, __fastcall (first ecx, last edx), `ret 4`. Callers: CScriptBase::OnScriptedEntityActivated 0x00CB8960, Sort 0x00CBDFD0, Update 0x00CBE010.',AM,'Callees: __introsort_loop 0x00CBD700, __insertion_sort 0x00CBCF20, __unguarded_insertion_sort_aux 0x00CBB270.'],
 ['FABLE_RETAIL_STLP_SORT_FASTCALL','FABLE_RETAIL_STLP_SORT_FASTCALL_BODY'],AINC,AE+'template void __fastcall std::sort<TEntry*, TCompare>(TEntry*, TEntry*, TCompare);\n')
NM='Name: FableWin.pdb and Ego_d.pdb have this member. Fable.exe holds no reference to it.'
row('00cbdfd0','CVectorMap<unsigned __int64, CCountedPointer<CActiveEntityScriptBase> >::Sort() -- sorts the entries and clears Dirty',
 ['Retail: Fable.exe (TLC, VC7.1) @ 0x00CBDFD0.',AM,'Callee: the std::sort 0x00CBDEF0 of these entries, which fixes the type.',NM],
 ['FABLE_RETAIL_STLP_SORT_FASTCALL','FABLE_RETAIL_CVECTORMAP_SORT'],AINC,AT+'template void CVectorMap<unsigned __int64, TScript>::Sort();\n')
row('00cbe010','CVectorMap<unsigned __int64, CCountedPointer<CActiveEntityScriptBase> >::Update() -- sorts the entries if Dirty is set, and clears it',
 ['Retail: Fable.exe (TLC, VC7.1) @ 0x00CBE010.',AM,'Callee: the std::sort 0x00CBDEF0 of these entries, which fixes the type.',NM],
 ['FABLE_RETAIL_STLP_SORT_FASTCALL','FABLE_RETAIL_CVECTORMAP_SORT'],AINC,AT+'template void CVectorMap<unsigned __int64, TScript>::Update();\n')
row('00cbd5d0','CVectorMap<unsigned __int64, CCountedPointer<CActiveEntityScriptBase> >::Insert(key, value) -- appends the pair and sets Dirty',
 ['Retail: Fable.exe (TLC, VC7.1) @ 0x00CBD5D0, 145 bytes, `ret 8`.',AM,'Callees: the vector _M_insert_overflow 0x00CBC850 of these entries, which fixes the type; operator delete 0x00BFE9BC.',NM],
 ['FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE','FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE','FABLE_RETAIL_STLP_VECTOR','FABLE_STLP_OUTOFLINE_UNINIT_COPY','FABLE_STLP_OUTOFLINE_UNINIT_FILL_N','FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL'],AINC,AT+'template void CVectorMap<unsigned __int64, TScript>::Insert(const unsigned __int64&, const TScript&);\n')
BS=CS+['FABLE_RETAIL_CSYMBOLMAP','FABLE_RETAIL_CSYMBOLMAP_SLONGMAP']
BINC=['stlport/fable_containers.h','fable_string.h','engine/CCountedPointer.h','engine/CSymbolMap.h']
BT='class CEntityScriptBindingBase;\n\ntypedef CCountedPointer<CEntityScriptBindingBase> TBinding;\ntypedef CVectorMap<CCharString, TBinding, CCompareString<TBinding> > TMap;\n'
BM='Map: CScriptBase::EntityScriptBindings, CVectorMap<CCharString, CCountedPointer<CEntityScriptBindingBase>, CCompareString<..> > (Ego_r.pdb), 12-byte entries.'
row('00cbdff0','CVectorMap<CCharString, CCountedPointer<CEntityScriptBindingBase>, CCompareString<..> >::Sort() -- sorts the entries and clears Dirty',
 ['Retail: Fable.exe (TLC, VC7.1) @ 0x00CBDFF0.',BM,'Callee: the std::sort 0x00CBDF70 of these entries, which fixes the type.',NM],
 ['FABLE_RETAIL_STLP_SORT_FASTCALL','FABLE_RETAIL_CVECTORMAP_SORT']+BS,BINC,BT+'template void TMap::Sort();\n')
row('00cbe030','CVectorMap<CCharString, CCountedPointer<CEntityScriptBindingBase>, CCompareString<..> >::Update() -- sorts the entries if Dirty is set, and clears it',
 ['Retail: Fable.exe (TLC, VC7.1) @ 0x00CBE030.',BM,'Callee: the std::sort 0x00CBDF70 of these entries, which fixes the type.',NM],
 ['FABLE_RETAIL_STLP_SORT_FASTCALL','FABLE_RETAIL_CVECTORMAP_SORT']+BS,BINC,BT+'template void TMap::Update();\n')
row('00cba190','CVectorMap<CCharString, CCountedPointer<CEntityScriptBindingBase>, CCompareString<..> >::LowerBound(key) -- the first entry whose name does not sort before the key',
 ['Retail: Fable.exe (TLC, VC7.1) @ 0x00CBA190, 96 bytes, `ret 4`. The const overload is 0x00CBA1F0.',BM,'Name: FableWin.pdb. Callee: CCharString::FastCompare 0x009E6530.'],
 BS+['FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29','FABLE_RETAIL_LAYERED_NAVIGATION_LINES_PASS32','FABLE_RETAIL_CVECTORMAP_LOWERBOUND_COUNT_FIRST'],BINC,BT+'template TMap::iterator TMap::LowerBound(const CCharString&);\n')
