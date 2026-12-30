# deftry.py ROWFILE DEFINE [SYMBOL ...]: per row, changed sections when DEFINE is set on the command line (trial only)
import os,sys,subprocess
sys.path[:0]=[os.environ['LT']+'/naming_batch',os.environ['LT']+'/coordinator']; import decl_check as DC, census_pairs as CP
from objeq_rename import N
L=os.environ['L']; os.chdir(os.environ['W']); ent=CP.catalog('.'); SF={l.split('\t')[0]:l.rstrip('\n').split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv')}
def sect(p):
    s,y=DC.read(p); return {k:(s[i]['size'],s[i]['raw'],[(o,t,N(y[j]['name']) if y[j]['name'][0]!='$' else '$') for o,j,t in s[i]['rel']]) for k,i in DC._key(s).items() if not k[1].startswith('.debug')}
for b in open(sys.argv[1]).read().split():
    P=[]
    for i,x in enumerate(([],['/D'+sys.argv[2]])):
        p=f'{L}/nv/sp/dt{i}_{b}.obj'; r=subprocess.run(['python3','-I',os.environ['LT']+'/c32x/fx/cc.py','rebuild/src/compiled/'+ent[b]['Source'],p]+x+(ent[b].get('CompilerFlags') or '').split(),capture_output=True,text=True); P.append(sect(p) if r.returncode==0 else r.stdout[:300])
    if any(isinstance(x,str) for x in P): print(b,'FAIL',P[1] if isinstance(P[1],str) else P[0]); continue
    H,Q=P; print(b,'; '.join(('OWN ' if k[2]==SF.get(b) else '')+('gone' if k not in Q else 'new' if k not in H else 'names' if H[k][:2]==Q[k][:2] else 'BYTES')+' '+str(k[2])[:75] for k in sorted(set(H)|set(Q),key=str) if H.get(k)!=Q.get(k)) or 'same',flush=True)
