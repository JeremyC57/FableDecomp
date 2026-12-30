# gained.py LANEDIR ROWSFILE NAMES.tsv [W=tree]: the builder's step 5 on trial objects: pick-any copies that differ from their home (pk_all NEQ) and that the row's HEAD object does not have. LANEDIR/obj/h and obj/n
import sys,os,subprocess,re
from concurrent.futures import ThreadPoolExecutor
S=os.environ['S']; W=os.environ.get('GW') or S+'/lanes/CD2/tree'; pk=W+'/tools/decomp_pipeline/linux_lane/lane_tools/pk_all/pk_all.py'; D=os.path.abspath(sys.argv[1])
NM=dict(l.rstrip('\n').split('\t')[:2] for l in open(sys.argv[3])); slf={}
for l in open(W+'/rebuild/oracles/self_symbols.tsv',errors='replace'):
    q=l.split('\t'); slf[q[0]]=q[1] if len(q)>1 else ''
def run(o,r,leaf): return subprocess.run(['python3','-I','-B',pk,o,r]+(['--leaf='+leaf] if leaf else [])+['--tsv'],capture_output=True,text=True,cwd=W).stdout
neq=lambda t:{(q[2],q[-1]) for q in (l.split('\t') for l in t.splitlines()) if q and q[0]=='NEQ' and len(q)>2}
def one(r):
    h=f'{D}/obj/h/{r}.obj'; return r,neq(run(f'{D}/obj/n/{r}.obj',r,NM.get(r,'')))-(neq(run(h,r,slf.get(r,''))) if os.path.exists(h) else set())
R=[l[:8] for l in open(sys.argv[2]) if re.match('[0-9a-f]{8}',l)]; A={}
with ThreadPoolExecutor(3) as ex:
    for r,g in ex.map(one,R):
        for x in g: A.setdefault(x,[]).append(r)
for (t,s),rs in sorted(A.items()): print('GAINED',t,s[:140],' '.join(rs))
print('rows',len(R),'gained copies',len(A))
