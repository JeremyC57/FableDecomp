import io,contextlib,os,subprocess
from sw import *
from concurrent.futures import ThreadPoolExecutor
exec('def both(name,src):\n'+open('s4.py').read().split('def both(name,src):\n')[1].split('\nif __name__')[0])
b=open(D+'src/00aca830.cpp').read(); R='#define FABLE_RETAIL_STLP_VECTOR_RESERVE\n'; X='FABLE_RETAIL_STLP_VECTOR_'
v=lambda *n:b.replace(R,R+''.join('#define %s\n'%x for x in n))
et='extern template C3DVector* std::vector<C3DVector>::_M_allocate_and_copy<%s>(size_t, %s, %s);\n'
nsp='namespace QuadricOptimiserInternals {\n'
AC=X+'RESERVE_ALLOCATE_AND_COPY'
vs=[('b',b),('c_ac',v(X+'C',AC)),('c_ac_decl',v(X+'C',AC,X+'ALLOCATE_COPY_DECL')),('ac_decl',v(AC,X+'ALLOCATE_COPY_DECL')),('ac_decl_c',v(AC,X+'ALLOCATE_COPY_DECL','FABLE_RETAIL_STLP_VECTOR_RESERVE_CONST_SOURCE_PASS33')),('c_ac_decl_c',v(X+'C',AC,X+'ALLOCATE_COPY_DECL','FABLE_RETAIL_STLP_VECTOR_RESERVE_CONST_SOURCE_PASS33'))]
RS='?reserve@?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@QAEXI@Z'
def go(v):
    r=both(*v)
    t=subprocess.run(['python3','-c','import sys,os;sys.path.insert(0,os.environ["L"]+"/t");import cmpx;print(cmpx.cmpr(*sys.argv[1:4]))','00920ff0',V+'v_%s.obj'%v[0],RS],capture_output=True,text=True)
    return r+(t.stdout or t.stderr[-200:],) if isinstance(r,tuple) else r+[t.stdout.strip() or t.stderr[-200:]]
with ThreadPoolExecutor(3) as ex:
    for r in ex.map(go,vs): print(*r,sep=' | ')
