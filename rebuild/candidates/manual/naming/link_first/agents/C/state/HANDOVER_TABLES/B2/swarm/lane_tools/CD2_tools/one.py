# one.py NEWOBJ HEADOBJ LEAF: changed sections and pk_all's NEQ / reached NOADDR lines
import sys,os,subprocess; sys.path[:0]=[os.environ['LT']+'/naming_batch',os.environ['LT']+'/coordinator']
import decl_check as DC
from objeq_rename import N
def sect(p):
    s,y=DC.read(p); return {k:(s[i]['size'],s[i]['raw'],[(o,t,N(y[j]['name']) if y[j]['name'][0]!='$' else '$') for o,j,t in s[i]['rel']]) for k,i in DC._key(s).items() if not k[1].startswith('.debug')}
n,h,a,leaf=sys.argv[1:5]; H,Q=sect(h),sect(n)
for k in sorted(set(H)|set(Q),key=str):
    if H.get(k)!=Q.get(k): print('gone' if k not in Q else 'new' if k not in H else 'names' if H[k][:2]==Q[k][:2] else 'BYTES',str(k)[:200])
for l in subprocess.run(['python3','-I','-B',os.environ['LT']+'/pk_all/pk_all.py',n,a,'--leaf='+leaf,'--tsv','--nohome=rebuild/oracles/nohome_copies.tsv','--reach-vtables'],capture_output=True,text=True).stdout.splitlines():
    if l.startswith('NEQ') or '\ty\t' in l and l.startswith('NOADDR'): print(l[:220])
