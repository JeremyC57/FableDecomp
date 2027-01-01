"""cure2.py DIR : 005c2118 005c6b26 005bedcb with stlport/fable_vector_long_speed.h before the size pragma (as 005c71aa); DIR l: also the two LowerBound switches"""
import os,sys,glob
S=os.environ['S']; d=sys.argv[1]; R=['005c2118','005c6b26','005bedcb']
for a in R:
    h=glob.glob(S+'/lanes/ED2/snap/rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]; L=open(h,encoding='latin1',newline='').read().replace('\r\n','\n').split('\n')
    L=[l for l in L if not l.startswith('#pragma optimize("s", on)')]; i=min(j for j,l in enumerate(L) if l.startswith('#include') and 'fable_compiler' not in l)
    sw=[] if len(sys.argv)<3 or a=='005c2118' else [s for s in('#define FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER','#define FABLE_RETAIL_CVECTORMAP_CONST_LOWERBOUND_SPEED_OWNER_PASS27') if s not in '\n'.join(L)]
    L[i:i]=sw+['#include "stlport/fable_vector_long_speed.h"   // 0x00440590, 0x004428F0: speed code','#ifdef _MSC_VER','#pragma optimize("s", on)','#endif']
    p=d+'/'+h.split('/snap/')[1]; os.makedirs(os.path.dirname(p),exist_ok=True); open(p,'w',encoding='latin1',newline='').write('\n'.join(L))
open(d+'/rows','w').write('\n'.join(R)+'\n')
