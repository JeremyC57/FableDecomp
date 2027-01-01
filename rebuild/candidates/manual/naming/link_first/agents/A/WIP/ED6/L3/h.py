"""h.py : 00afe910 (its erase copy reaches __copy<CArray<long>*>, which then copies through operator=) -> w/h2. The three PreparePrimitives rows are left out (h_sw.py h_try.py)."""
import os
exec(open(os.environ['S']+'/keep/ED6/L3/f.py').read().split("rows=[]")[0].replace("D='w/f1/'","D='w/h2/'"))
p,t=rd('00afe910'); i=t.index('#include'); t=t[:i]+'#define FABLE_RETAIL_STLP_VECTOR_ASSIGN   // the copy of CArray<long> goes through operator= 0x00AF72D0\n'+t[i:]; wr(p,t); open(D+'rows','w').write('00afe910\n')
