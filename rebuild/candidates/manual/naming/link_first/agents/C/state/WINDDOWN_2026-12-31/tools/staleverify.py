import re,subprocess,os,collections
from concurrent.futures import ThreadPoolExecutor
S='/tmp/claude-0/s/912842151751/scratchpad/'; O=S+'tmp1/stale/o/'
ps=open('rebuild/build_candidates.ps1',encoding='utf-8',errors='replace').read()
ent={}
for m in re.finditer(r"\[pscustomobject\]@\{(.*?)\n\s*\}",ps,re.S):
    kv=dict(re.findall(r"(\w+)\s*=\s*'([^']*)'",m[1])); ent[kv.get('Address')]=kv
L=[l.rstrip('\n').split('\t') for l in open(S+'tmp1/stale_lines.tsv',encoding='utf-8')]
rows=sorted({b for t,s,n,r in L for b in r.replace(',',' ').split()})
def cc(a):
    kv=ent.get(a)
    if not kv: return a,None,'no entry'
    o=O+a+'.obj'
    try: os.remove(o)
    except OSError: pass
    fl=[f for f in kv.get('CompilerFlags','').split() if f not in ('/O2','/Oy','/W3')]
    p=subprocess.run(['timeout','100','python3','-I','tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py','rebuild/src/compiled/'+kv['Source'],o]+fl,capture_output=True,text=True)
    if not os.path.exists(o): return a,None,'CC '+(p.stdout+p.stderr)[-200:]
    t=subprocess.run(['objdump','-t',o],capture_output=True,text=True).stdout
    return a,{l.split()[-1] for l in t.splitlines() if l.startswith('[')},''
with ThreadPoolExecutor(2) as ex: R={a:(s,e) for a,s,e in ex.map(cc,rows)}
bad=[a for a in rows if R[a][0] is None]; print('rows',len(rows),'not compiled',[(a,R[a][1][:90]) for a in bad])
out=[]
for t,s,n,r in L:
    st=[]
    for b in r.replace(',',' ').split():
        y=R[b][0]; st.append('?' if y is None else 'IN' if n in y else 'GONE')
    out.append((t,s,n,r,' '.join(st)))
print(collections.Counter(o[4] for o in out))
open(S+'tmp1/stale_verified.tsv','w').write(''.join('\t'.join(o)+'\n' for o in out))
