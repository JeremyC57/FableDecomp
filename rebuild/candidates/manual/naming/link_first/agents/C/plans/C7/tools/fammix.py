"""fammix.py NAME ADDR... -- OPT... : one trial TU with several families (typedefs renamed per family)."""
import sys; sys.path[:0]=['.','pylib']
from famgen import *; import objcmp
i=sys.argv.index('--'); nm=sys.argv[1]; A=sys.argv[2:i]; O=sys.argv[i+1:]
ds=[];inc=[];tl=[]
for a in A:
    f,n,P=fam.F[a]; d,ic,T,C=TY[f]
    for x in d: ds.append(x) if x not in ds else None
    for x in ic: inc.append(x) if x not in inc else None
    l=['typedef %s TElem_%s;'%(T,f),'typedef %s TLess_%s;'%(C.replace('TElem','TElem_'+f),f)]
    for x in l: tl.append(x) if x not in tl else None
    tl.append(inst(n).replace('TElem','TElem_'+f).replace('TLess','TLess_'+f))
s=ME+'/tmp/x_%s.cpp'%nm; open(s,'w').write('\n'.join(D(*(ds+O))+['#include '+x for x in inc]+tl)+'\n'); o=s[:-4]+'.obj'
rc=subprocess.run(['bash',ME+'/tools/trial2.sh',s,o]+([os.environ['XF']] if os.environ.get('XF') else [])).returncode; print('rc',rc)
if not rc:
    for a in A:
        f,n,P=fam.F[a]; r,T=objcmp.cmp(o,P,int(a,16)); print(f,a,n,r,' '.join('%08x=%s'%(t,'OK' if '%08x'%t in fam.F and fam.F['%08x'%t][2]==q else q[:60]) for q,t in T))
