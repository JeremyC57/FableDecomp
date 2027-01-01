"""e6.py : 005ff190, operator[] of its maps declared only; the step 0x00429CFB and the rest of the chain are then not written here -> w/e6"""
import os
exec(open(os.environ['S']+'/keep/ED6/L3/f.py').read().split("rows=[]")[0].replace("D='w/f1/'","D='w/e6/'"))
p,t=rd('005ff190'); i=t.index('#define ')
t=t[:i]+'#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY   // map<unsigned long, CUIState>::operator[] 0x0042D5B1 and the one of map<long, pair<long, long> > are called\n'+t[i:]
wr(p,t); open(D+'rows','w').write('005ff190\n')
