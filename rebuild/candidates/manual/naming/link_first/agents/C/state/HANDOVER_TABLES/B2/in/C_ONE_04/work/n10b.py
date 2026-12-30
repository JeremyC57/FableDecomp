"""n10.py : cures after the 6b trial of 30 Dec (20 pairs): no new pick-any copy of a strong home, template instances as template definitions, one file for functions of one .cpp"""
import re,os,shutil
from base import *
st='w/C_ONE_04/rebuild/'
def p(a): return st+'src/compiled/'+ent[a]['Source']
def rd(q): return open(q,encoding='latin1',newline='').read().replace('\r\n','\n')
def wr(q,t): os.makedirs(os.path.dirname(q),exist_ok=True); open(q,'w',encoding='latin1',newline='').write(t)
def ed(a,*s):
    t=rd(p(a))
    for o,n in s: assert t.count(o)==1,(a,o[:80],t.count(o)); t=t.replace(o,n)
    wr(p(a),t)
# 5 template members and function templates: a template definition with one instance (pick-any, as in Fable.exe's own files), not a specialisation
ed('0075f4e0',('template <> C3DVector* vector<C3DVector>::erase(C3DVector* position)\n','template <class T, class A> T* vector<T, A>::erase(T* position)\n'),
 ('    return position;\n}\n}','    return position;\n}\ntemplate C3DVector* vector<C3DVector>::erase(C3DVector* position);\n}'))
ed('0088c7c0',('template <> void __fastcall __push_heap(SKeyedPair* first, int hole, int top, SKeyedPair value, SKeyGreater comp)\n{\n    int parent','template <class _It, class _Dist, class _Tp, class _Cmp> void __fastcall __push_heap(_It first, _Dist hole, _Dist top, _Tp value, _Cmp comp)\n{\n    _Dist parent'),
 ('    first[hole] = value;\n}\n}\n','    first[hole] = value;\n}\ntemplate void __fastcall __push_heap(SKeyedPair*, int, int, SKeyedPair, SKeyGreater);\n}\n'))
ed('008ac180',('ForwardIter __fastcall __uninitialized_fill_n(ForwardIter first, Size n, const T& x, const __false_type&);\ntemplate <> CScriptThing* __fastcall __uninitialized_fill_n(CScriptThing* first, unsigned int n, const CScriptThing& x, const __false_type&)\n{\n    CScriptThing* cur = first;\n','ForwardIter __fastcall __uninitialized_fill_n(ForwardIter first, Size n, const T& x, const __false_type&)\n{\n    ForwardIter cur = first;\n'),
 ('        new (cur) CScriptThing(x);\n    return cur;\n}\n}\n','        new (cur) T(x);\n    return cur;\n}\ntemplate CScriptThing* __fastcall __uninitialized_fill_n(CScriptThing*, unsigned int, const CScriptThing&, const __false_type&);\n}\n'))
