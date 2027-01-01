"""v.py DIR ONE ERASE : trial texts of the three rows + header switch FABLE_RETAIL_STLP_VECTOR_GROWTH_CALLS. ONE: how the single element is made in _M_insert_overflow; ERASE: d = declared specialization, n = noinline for all"""
import os,sys
dst,one,er=sys.argv[1:4]
exec(open(os.environ['S']+'/keep/ED6/L3/f.py').read().split("rows=[]")[0].replace("D='w/f1/'","D=dst+'/'"))
SW='FABLE_RETAIL_STLP_VECTOR_GROWTH_CALLS'
B='''#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_NOINLINE
#define %s
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_TRIVIAL_BACKWARD_PASS22
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_STLP_COPY_NOINLINE
'''%SW+('#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_NOINLINE\n' if er=='n' else '')
Z='''#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "engine/CArray.h"
template<> CArray<long>* std::vector<CArray<long> >::erase(CArray<long>* first, CArray<long>* last);   // 0x00AF7910
'''
for a in '00afcc30 00b03ca0 00b1f200'.split():
    p,t=rd(a); i=t.index('#define'); t=t[:i]+B+t[i:]
    if er=='d': j=t.index('\n#include')+1; t=t[:j]+Z+t[j:]
    wr(p,t)
open(D+'rows','w').write('00afcc30\n00b03ca0\n00b1f200\n')
h='include/stlport/fable_containers.h'; t=open(R+h,encoding='latin1').read(); ON='#if defined(%s) && defined(_MSC_VER)\n'%SW
i=t.index('vector<_Tp,_Alloc>::_M_fill_insert(iterator position'); k='            _Tp x_copy=x;\n'; i=t.index(k,i)
t=t[:i]+ON+'#pragma inline_depth(0)\n#endif\n'+k+ON+'#pragma inline_depth()\n#endif\n'+t[i+len(k):]
k='    if(fillLength==1) {_Construct(newFinish,x);++newFinish;}\n#endif\n'; assert t.count(k)==1
X={'c0':('0','_Construct(newFinish,x)'),'c1':('1','_Construct(newFinish,x)'),'c2':('2','_Construct(newFinish,x)'),'n0':('0','new(newFinish) _Tp(x)'),'n1':('1','new(newFinish) _Tp(x)')}[one]
t=t.replace(k,'''#if defined(%s) && defined(_MSC_VER)
#pragma inline_depth(%s)
    if(fillLength==1) {%s;
#pragma inline_depth()
    ++newFinish;}
#else
'''%(SW,X[0],X[1])+k[:-len('#endif\n')]+'#endif\n#endif\n')
i=t.index('void vector<_Tp,_Alloc>::_M_insert_overflow(iterator position,const _Tp& x,const __false_type&'); k='    _M_clear();_M_set(newStart,newFinish,newStart+len);\n'; i=t.index(k,i)
t=t[:i]+ON+'#pragma inline_depth(0)\n    _M_clear();\n#pragma inline_depth()\n    _M_set(newStart,newFinish,newStart+len);\n#else\n'+k+'#endif\n'+t[i+len(k):]
os.makedirs(D+'rebuild/include/stlport',exist_ok=True); open(D+'rebuild/'+h,'w',encoding='latin1').write(t)
