"""h.py : 00afcc30 00b03ca0 00b1f200 00afe910: every helper copy as in Fable.exe, by switches of stlport/fable_containers.h (one new) and two declarations -> w/h2"""
import os
exec(open(os.environ['S']+'/keep/ED6/L3/f.py').read().split("rows=[]")[0].replace("D='w/f1/'","D='w/h2/'"))
A='#define FABLE_RETAIL_STLP_VECTOR_ASSIGN   // the copy of CArray<long> goes through operator= 0x00AF72D0\n'
SW='FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_VALUE_CALLED'
B='''// Helper copies of vector<long> and vector<CArray<long> >: this file's inline budget would expand them into each other; in Fable.exe they call each other.
'''+A+'''#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_NOINLINE   // resize calls 0x00440F00 and 0x00AFE7C0
#define %s   // 0x00AFE7C0 calls the copy constructor 0x00514160
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE   // 0x00440990
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_TRIVIAL_BACKWARD_PASS22
#define FABLE_RETAIL_STLP_FILL_NOINLINE   // 0x0043DF80
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY   // 0x00AFE5C0
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N   // 0x00AFE4B0
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE   // 0x00AFE7C0 calls it
'''%SW
Z='''#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "engine/CArray.h"
template<> CArray<long>* std::vector<CArray<long> >::erase(CArray<long>* first, CArray<long>* last);   // 0x00AF7910: resize 0x00AFE910 calls it
template<> void std::vector<CArray<long> >::_M_insert_overflow(CArray<long>* position, const CArray<long>& x, const __false_type&, size_type fill_len, bool atend);   // 0x00AFE6F0
'''
for a in '00afcc30 00b03ca0 00b1f200 00afe910'.split():
    p,t=rd(a)
    if a=='00afe910': i=t.index('#include'); t=t[:i]+A+t[i:]
    else: i=t.index('#define'); t=t[:i]+B+t[i:]; j=t.index('\n#include')+1; t=t[:j]+Z+t[j:]
    wr(p,t)
open(D+'rows','w').write('00afcc30\n00b03ca0\n00b1f200\n00afe910\n')
h='include/stlport/fable_containers.h'; t=open(R+h,encoding='latin1').read()
i=t.index('vector<_Tp,_Alloc>::_M_fill_insert(iterator position'); k='            _Tp x_copy=x;\n'; i=t.index(k,i)
t=t[:i]+'''#if defined(%s) && defined(_MSC_VER)
// Opt-in (rows 0x00AFCC30 0x00B03CA0 0x00B1F200). Inline-budget: inline_depth(0) -- 0x00AFE7C0 calls the element's copy constructor 0x00514160 for the saved
// value; the raised budget of those three files (/d2inlT) would expand it.
#pragma inline_depth(0)
#endif
'''%SW+k+'''#if defined(%s) && defined(_MSC_VER)
#pragma inline_depth()
#endif
'''%SW+t[i+len(k):]; os.makedirs(D+'rebuild/include/stlport',exist_ok=True); open(D+'rebuild/'+h,'w',encoding='latin1').write(t)
