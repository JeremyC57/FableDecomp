"""g.py DIR U C M E : U uninit D decl/O out of line; C copy ctor O noinline/D decl; M _M_clear S specialization declared/B with noinline body/P pragma; E erase S/B/0"""
import os,sys
dst,U,C,M,E_=sys.argv[1:6]
exec(open(os.environ['S']+'/keep/ED6/L3/f.py').read().split("rows=[]")[0].replace("D='w/f1/'","D=dst+'/'"))
B='#define FABLE_RETAIL_STLP_VECTOR_ASSIGN\n'+{'O':'#define FABLE_RETAIL_STLP_VECTOR_COPY_OUTOFLINE\n','D':'#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY\n','0':''}[C]+{'D':'#define FABLE_RETAIL_STLP_UNINIT_FALSE_FASTCALL_DECL\n','O':'#define FABLE_STLP_OUTOFLINE_UNINIT_COPY\n#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N\n'}[U]+'''#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_NOINLINE
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_TRIVIAL_BACKWARD_PASS22
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_STLP_COPY_NOINLINE
'''
Z='#include "fable_compiler.h"\n#include "rebuild_abi.h"\n#include "engine/CArray.h"\n'
if E_=='S': Z+='template<> CArray<long>* std::vector<CArray<long> >::erase(CArray<long>* first, CArray<long>* last);   // 0x00AF7910\n'
if M=='S': Z+='template<> void std::vector<CArray<long> >::_M_clear();   // 0x00AFE6B0\n'
if M=='B': Z+='''template<> __declspec(noinline) void std::vector<CArray<long> >::_M_clear() {
    std::_Destroy(this->_M_start,this->_M_finish);
    this->_M_end_of_storage.deallocate(this->_M_start,this->_M_end_of_storage._M_data-this->_M_start);
}
'''
if M=='P': B='#define FABLE_TRY_CLEAR\n'+B
for a in '00afcc30 00b03ca0 00b1f200'.split():
    p,t=rd(a); i=t.index('#define'); t=t[:i]+B+t[i:]; j=t.index('\n#include')+1; wr(p,t[:j]+Z+t[j:])
open(D+'rows','w').write('00afcc30\n00b03ca0\n00b1f200\n')
h='include/stlport/fable_containers.h'; t=open(R+h,encoding='latin1').read()
i=t.index('void vector<_Tp,_Alloc>::_M_insert_overflow(iterator position,const _Tp& x,const __false_type&'); k='    _M_clear();_M_set(newStart,newFinish,newStart+len);\n'; i=t.index(k,i)
t=t[:i]+'#ifdef FABLE_TRY_CLEAR\n#pragma inline_depth(0)\n    _M_clear();\n#pragma inline_depth()\n    _M_set(newStart,newFinish,newStart+len);\n#else\n'+k+'#endif\n'+t[i+len(k):]
os.makedirs(D+'rebuild/include/stlport',exist_ok=True); open(D+'rebuild/'+h,'w',encoding='latin1').write(t)
