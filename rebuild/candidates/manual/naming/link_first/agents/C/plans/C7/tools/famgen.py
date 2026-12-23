"""famgen.py: sort/heap family rows on the shared STLport header by explicit instantiation (the landed NF85 / NF87 / minion 0x0093xxxx recipes).
code(addr) -> the code part of the row ; multi(fam) -> one trial TU with every algorithm of a family."""
import sys; sys.path[:0]=['.','pylib']
from base import *
import fam
D=lambda *n: ['#define FABLE_RETAIL_'+x for x in n]
CMPINL=['CCHARSTRING','CCHARSTRING_LESS_INLINE','CBASICSTRING_LESS_BODY']
SP=['CCHARSTRING','CSYMBOLMAP','CSYMBOLMAP_SLONGMAP','ANIMATION_EVENTS_LOAD_PASS29','LAYERED_NAVIGATION_LINES_PASS32','STRING_PAIR_ORDER_PASS33']   # the landed 0x00A6F070 / 0x009E66F0 set
TY={'SYM':(SP,['"fable_string.h"','"engine/CSymbolMap.h"'],'std::pair<CCharString, CSymbolMap::CSymbolInfo>','CCompareString<CSymbolMap::CSymbolInfo>'),
 'CD':(SP,['"fable_string.h"','"engine/CSymbolMap.h"','"engine/C3DDummyObject.h"'],'std::pair<CCharString, C3DDummyObject>','CCompareString<C3DDummyObject>'),
 'CH':(SP+['C3DVECTOR','C3DHELPERPOINT_LAYOUT_PASS27'],['"fable_string.h"','"engine/CSymbolMap.h"','"engine/C3DHelperPoint.h"'],'std::pair<CCharString, C3DHelperPoint>','CCompareString<C3DHelperPoint>'),
 'KH':(['C3DVECTOR','C3DHELPERPOINT_LAYOUT_PASS27'],['"rebuild_abi.h"','"stlport/fable_containers.h"','"engine/C3DHelperPoint.h"','"engine/CVectorMap.h"'],'std::pair<unsigned long, C3DHelperPoint>','CKeyPairCompareLess<unsigned long, C3DHelperPoint>'),
 'KD':(['C3DVECTOR'],['"rebuild_abi.h"','"stlport/fable_containers.h"','"engine/C3DDummyObject.h"','"engine/CVectorMap.h"'],'std::pair<unsigned long, C3DDummyObject>','CKeyPairCompareLess<unsigned long, C3DDummyObject>'),
 'KK':([],['"rebuild_abi.h"','"stlport/fable_containers.h"'],'std::pair<unsigned long, unsigned long>','std::less<TElem>'),
 'FL':([],['"rebuild_abi.h"','"stlport/fable_containers.h"'],'float','std::less<float>')}
OPT={'__copy_backward':['STLP_RANDOM_ACCESS_COPY_BACKWARD','STLP_PASS22_COPY_BACKWARD_FASTCALL'],'__unguarded_linear_insert':['STLP_SORT_INTERNALS','STLP_UNGUARDED_LINEAR_INSERT_BODY'],
 '__linear_insert':['STLP_SORT_INTERNALS'],'__unguarded_insertion_sort_aux':['STLP_UNGUARDED_INSERTION_SORT_AUX_BODY'],'__insertion_sort':['STLP_INSERTION_SORT_BODY'],
 '__final_insertion_sort':['STLP_FINAL_INSERTION_SORT_BODY','STLP_SORT_FASTCALL'],'__unguarded_partition':['STLP_SORT_INTERNALS'],'__introsort_loop':['STLP_INTROSORT_LOOP'],
 'sort':['STLP_SORT_FASTCALL','STLP_SORT_FASTCALL_BODY'],'__push_heap':['STLP_DECAL_HEAP','STLP_ASTAR_REAL_PUSH_HEAP_PASS23','MINION_HEAP_ORIGINAL_ABI_PASS31'],'__adjust_heap':['STLP_HEAP','STLP_ADJUST_HEAP_BODY'],
 '__pop_heap':['STLP_HEAP'],'__make_heap':['STLP_HEAP','STLP_MAKE_HEAP_BODY'],'sort_heap':['STLP_HEAP','STLP_SORT_HEAP_BODY'],'__partial_sort':['STLP_PARTIAL_SORT_BODY','STLP_PARTIAL_SORT_INLINE_MAKE_HEAP']}
ARG={'__copy_backward':'TElem*, TElem*, TElem*, const std::random_access_iterator_tag&, int*','__unguarded_linear_insert':'TElem*, TElem, TLess','__linear_insert':'TElem*, TElem*, TElem, TLess',
 '__unguarded_insertion_sort_aux':'TElem*, TElem*, TElem*, TLess','__insertion_sort':'TElem*, TElem*, TLess','__final_insertion_sort':'TElem*, TElem*, TLess','__unguarded_partition':'TElem*, TElem*, TElem, TLess',
 '__introsort_loop':'TElem*, TElem*, TElem*, int, TLess','sort':'TElem*, TElem*, TLess','__push_heap':'TElem*, int, int, TElem, TLess','__adjust_heap':'TElem*, int, int, TElem, TLess',
 '__pop_heap':'TElem*, TElem*, TElem*, TElem, TLess, int*','__make_heap':'TElem*, TElem*, TLess, TElem*, int*','sort_heap':'TElem*, TElem*, TLess','__partial_sort':'TElem*, TElem*, TElem*, TElem*, TLess'}
def inst(n):
    r='TElem* ' if n in('__copy_backward','__unguarded_partition') else 'void '
    return 'template %s__fastcall std::%s(%s);'%(r,n,ARG[n])
def head(f,opts):
    d,inc,T,C=TY[f]
    return D(*(list(d)+opts))+['#include '+i for i in inc]+['typedef %s TElem;'%T,'typedef %s TLess;'%C]
def code(a,opts=None):
    f,n,P=fam.F[a]; return '\n'.join(head(f,opts or OPT[n])+[inst(n)])+'\n'
def multi(f,opts,names): return '\n'.join(head(f,opts)+[inst(n) for n in names])+'\n'
ALL='STLP_ASTAR_REAL_PUSH_HEAP_PASS23 MINION_HEAP_ORIGINAL_ABI_PASS31 STLP_DECAL_HEAP STLP_PARTIAL_SORT_BODY STLP_PARTIAL_SORT_INLINE_MAKE_HEAP STLP_HEAP STLP_MAKE_HEAP_BODY STLP_POP_HEAP_AUX_PASS22 STLP_SORT_HEAP_BODY STLP_SORT_INTERNALS STLP_INSERTION_SORT_BODY STLP_UNGUARDED_INSERTION_SORT_AUX_BODY STLP_INTROSORT_LOOP STLP_UNGUARDED_LINEAR_INSERT_BODY STLP_SORT_FASTCALL STLP_SORT_FASTCALL_BODY'.split()
if __name__=='__main__':
    import objcmp
    if sys.argv[1]=='multi':       # multi FAM [names...]
        f=sys.argv[2]; names=sys.argv[3:] or [n for a,(g,n,P) in fam.F.items() if g==f]
        s=ME+'/tmp/m_%s.cpp'%f; open(s,'w').write(multi(f,ALL,names)); o=s[:-4]+'.obj'; L=[a for a,(g,n,P) in fam.F.items() if g==f and n in names]
    else:                          # one ADDR [OPT ...]
        a=sys.argv[2]; s=ME+'/tmp/f_%s.cpp'%a; open(s,'w').write(code(a,sys.argv[3:] or None)); o=s[:-4]+'.obj'; L=[a]
    rc=subprocess.run(['bash',ME+'/tools/trial2.sh',s,o]).returncode; print('rc',rc)
    if rc==0:
        for a in L:
            r,T=objcmp.cmp(o,fam.F[a][2],int(a,16)); own={'%08x'%t:q for q,t in T}
            print(a,fam.F[a][1],r,' '.join('%08x=%s'%(t,'OK' if '%08x'%t in fam.F and fam.F['%08x'%t][2]==q else q[:60]) for q,t in T))
