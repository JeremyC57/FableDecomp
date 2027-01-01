"""d.py DIR : the three rows with existing switches and two declared specializations only (no header change)"""
import os,sys
dst=sys.argv[1]
exec(open(os.environ['S']+'/keep/ED6/L3/f.py').read().split("rows=[]")[0].replace("D='w/f1/'","D=dst+'/'"))
B='''#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_STLP_VECTOR_COPY_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_NOINLINE
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_STLP_UNINIT_FALSE_FASTCALL_DECL
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_TRIVIAL_BACKWARD_PASS22
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
'''
Z='''#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "engine/CArray.h"
template<> CArray<long>* std::vector<CArray<long> >::erase(CArray<long>* first, CArray<long>* last);   // 0x00AF7910
template<> void std::vector<CArray<long> >::_M_clear();   // 0x00AFE6B0
'''
for a in '00afcc30 00b03ca0 00b1f200'.split():
    p,t=rd(a); i=t.index('#define'); t=t[:i]+B+t[i:]; j=t.index('\n#include')+1; wr(p,t[:j]+Z+t[j:])
open(D+'rows','w').write('00afcc30\n00b03ca0\n00b1f200\n')
