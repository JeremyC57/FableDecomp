# place of home and copy in the link order with thin rows mapped to their owner; names without a home that the differing copies call
import sys,os; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']); sys.path.insert(0,os.environ['KEEP']+'/used'); from scan import *
P={p[-12:-4]:p for p in open('w/J/cpps.txt').read().split()}
own={}
for l in subprocess.run(['grep','-rHoE','--include=*.cpp','#include "[^"]*src/compiled/[^"]*"','rebuild/src/compiled'],cwd=W,capture_output=True,text=True,errors='replace').stdout.splitlines():
    f,x=l.split(':',1); own[f[-12:-4]]=x.rstrip('"')[-12:-4]
def o(a):
    while a in own: a=own[a]
    return a
pos={l.strip():i for i,l in enumerate(open(W+'rebuild/oracles/link_order.txt'))}
first={tuple(l.split('\t')[:2]) for l in open(W+'rebuild/oracles/link_order_first.tsv',encoding='latin1')}
L=[l.rstrip('\n').split('\t') for l in open('w/J/PAIRS2.tsv',encoding='latin1')]; c=collections.Counter(); un=collections.Counter(); rows=[]
for src,h,a,g,u,rs,pl,p,v,fn in L:
    if p=='9': continue
    H,A=o(h),o(a); q='same unit' if H==A else 'not in the order' if H not in pos or A not in pos else 'behind' if pos[H]<pos[A] else 'before'
    gu='guarded' if (h,a) in first or (H,A) in first or (h,A) in first or (H,a) in first else 'not guarded'; c[v or 'not run',q,gu]+=1
    rows.append((h,a,H,A,q,gu,v,fn))
for k,n in sorted(c.items()): print(n,*k)
open('w/J/PLACE.tsv','w').write(''.join('\t'.join(r)+'\n' for r in rows))
for r in rows:
    if r[6]=='differs' and (r[4]!='behind' or r[5]!='guarded'): print('\t'.join(r)[:150])
