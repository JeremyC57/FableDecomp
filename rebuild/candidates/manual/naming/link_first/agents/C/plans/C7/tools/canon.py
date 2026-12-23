"""canon.py: STLport 4.6 algorithm names of the five sort/heap families, mangled by clang (i686-pc-windows-msvc). -> dict (family, algo) -> symbol"""
import sys; sys.path[:0]=['.','pylib']
from base import *
import clang.cindex as ci
FAM={'SYM':('std::pair<CCharString,CSymbolMap::CSymbolInfo>','CCompareString<CSymbolMap::CSymbolInfo>'),
 'KH':('std::pair<unsigned long,C3DHelperPoint>','CKeyPairCompareLess<unsigned long,C3DHelperPoint>'),
 'KD':('std::pair<unsigned long,C3DDummyObject>','CKeyPairCompareLess<unsigned long,C3DDummyObject>'),
 'KK':('std::pair<unsigned long,unsigned long>','std::less<std::pair<unsigned long,unsigned long> >'),
 'CH':('std::pair<CCharString,C3DHelperPoint>','CCompareString<C3DHelperPoint>'),
 'CD':('std::pair<CCharString,C3DDummyObject>','CCompareString<C3DDummyObject>'),
 'FL':('float','std::less<float>')}
SIG={'__copy_backward':('I,I2,D','I2','I,I,I2,const random_access_iterator_tag&,D*'),'__unguarded_linear_insert':('I,T,C','void','I,T,C'),'__linear_insert':('I,T,C','void','I,I,T,C'),
 '__unguarded_insertion_sort_aux':('I,T,C','void','I,I,T*,C'),'__insertion_sort':('I,C','void','I,I,C'),'__final_insertion_sort':('I,C','void','I,I,C'),
 '__unguarded_partition':('I,T,C','I','I,I,T,C'),'__introsort_loop':('I,T,D,C','void','I,I,T*,D,C'),'sort':('I,C','void','I,I,C'),'__push_heap':('I,D,T,C','void','I,D,D,T,C'),
 '__adjust_heap':('I,D,T,C','void','I,D,D,T,C'),'__pop_heap':('I,T,C,D','void','I,I,I,T,C,D*'),'__make_heap':('I,C,T,D','void','I,I,C,T*,D*'),'sort_heap':('I,C','void','I,I,C'),
 '__partial_sort':('I,T,C','void','I,I,I,T*,C')}
def run():
    h='class CCharString{public:int a;CCharString();CCharString(const CCharString&);};class CSymbolMap{public:class CSymbolInfo{public:int a;};};class C3DHelperPoint{int a;};class C3DDummyObject{int a;};\n'
    h+='template<class V> class CCompareString{};template<class K,class V> class CKeyPairCompareLess{};\nnamespace std{template<class A,class B> struct pair{A first;B second;};template<class T> struct less{};struct random_access_iterator_tag{};\n'
    for n,(t,r,p) in SIG.items(): h+='template<%s> %s __fastcall %s(%s);\n'%(','.join('class '+x for x in t.split(',')),r,n,p)
    h+='}\n'; L=[]
    for f,(T,C) in FAM.items():
        m={'I':T+'*','I2':T+'*','T':T,'C':C,'D':'int'}
        for n,(t,r,p) in SIG.items():
            L.append((f,n)); h+='void u_%d(){ void* q=(void*)&std::%s<%s >; }\n'%(len(L)-1,n,','.join(m[x] for x in t.split(',')))
    open(ME+'/tmp/canon.cpp','w').write(h)
    try: ci.Config.set_library_file('/usr/lib/llvm-18/lib/libclang-18.so.1')
    except Exception: pass
    tu=ci.Index.create().parse(ME+'/tmp/canon.cpp',args=['-target','i686-pc-windows-msvc','-fms-compatibility','-x','c++'])
    bad=[d.spelling for d in tu.diagnostics if d.severity>=3]; assert not bad,bad[:3]
    R={}
    for c in tu.cursor.get_children():
        if c.spelling.startswith('u_'):
            for x in c.walk_preorder():
                if x.kind==ci.CursorKind.DECL_REF_EXPR and x.referenced.kind==ci.CursorKind.FUNCTION_DECL: R[L[int(c.spelling[2:])]]=x.referenced.mangled_name
    return R
if __name__=='__main__':
    R=run(); allL={r.get('symbol'):a for a,r in selfs.items()}
    known=set(allL)|set(bind)
    print(len(R)); hit=[(k,allL.get(s,'used')) for k,s in R.items() if s in known]; print('already landed or bound with exactly this spelling:',len(hit)); print(hit)
    print(R[('KH','__pop_heap')]); 
