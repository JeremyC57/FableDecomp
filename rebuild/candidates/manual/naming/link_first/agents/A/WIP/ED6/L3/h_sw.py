"""h.py : 00afcc30 00b03ca0 00b1f200 00afe910: helper copies as in Fable.exe -> w/h2"""
import os
exec(open(os.environ['S']+'/keep/ED6/L3/f.py').read().split("rows=[]")[0].replace("D='w/f1/'","D='w/h2/'"))
A='''#define FABLE_RETAIL_STLP_VECTOR_ASSIGN   // the copy of CArray<long> goes through operator= 0x00AF72D0
'''
B='''#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_NOINLINE   // resize calls 0x00440F00
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE   // 0x00440F00 calls it
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_TRIVIAL_BACKWARD_PASS22
#define FABLE_RETAIL_STLP_FILL_NOINLINE   // 0x00440F00 calls 0x0043DF80
#define FABLE_RETAIL_STLP_COPY_NOINLINE   // erase 0x00AF7910 calls it
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_NOINLINE   // resize 0x00AFE910 calls 0x00AF7910
#define FABLE_RETAIL_STLP_VECTOR_COPY_OUTOFLINE   // 0x00514160
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY   // 0x00AFE5C0
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N   // 0x00AFE4B0
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE   // 0x00AFE7C0 calls it
'''
for a in '00afcc30 00b03ca0 00b1f200 00afe910'.split():
    p,t=rd(a); i=t.index('#include' if a=='00afe910' else '#define'); t=t[:i]+A+(B if a!='00afe910' else '')+t[i:]; wr(p,t)
open(D+'rows','w').write('00afcc30\n00b03ca0\n00b1f200\n00afe910\n')
