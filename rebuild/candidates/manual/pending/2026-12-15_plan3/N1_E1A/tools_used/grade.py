# grade.py <worker> <nworkers>: compile each planned emitter in wt_census and grade its ??_G against retail at the E1 address (pk_all --nohome addr:)
import os,sys,subprocess,csv
S=os.environ['S']; W=S+'/wt_census'; os.chdir(W)
LT='tools/decomp_pipeline/linux_lane/lane_tools'
import re
ps=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); ent={}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv=dict(re.findall(r"(\w+) = '([^']*)'", blk))
    if 'Address' in kv: ent[kv['Address'].lower().replace('0x','').zfill(8)]=kv
wk,nw=int(sys.argv[1]),int(sys.argv[2])
rows=[l.rstrip('\n').split('\t') for l in open(S+'/e1m/plan.tsv')]
rows=[r for r in rows if r[3] in ('vptr','novptr')][wk::nw]
rp=S+f'/e1m/res_{wk}.tsv'; done={l.split('\t')[0] for l in open(rp)} if os.path.exists(rp) else set(); out=open(rp,'a')
for a,g,em,k in rows:
    if a in done: continue
    kv=ent.get(em)
    if not kv: out.write(f'{a}\t{g}\t{em}\t{k}\tNO_CATALOG\n'); out.flush(); continue
    o=S+f'/e1m/obj/{em}_{wk}.obj'; os.makedirs(os.path.dirname(o),exist_ok=True)
    fl=[f for f in kv.get('CompilerFlags','').split() if f not in ('/O2','/Oy','/W3')]
    r=subprocess.run([sys.executable,'-I',LT+'/c32x/fx/cc.py','rebuild/src/compiled/'+kv['Source'],o]+fl,capture_output=True,text=True)
    if r.returncode or not os.path.exists(o): out.write(f'{a}\t{g}\t{em}\t{k}\tCOMPILE_FAIL\n'); out.flush(); continue
    nh=S+f'/e1m/nh_{wk}.tsv'; open(nh,'w').write(f'{g}\taddr:{a}\te1m\n')
    p=subprocess.run([sys.executable,'-I','-B',LT+'/pk_all/pk_all.py',o,em,'--tsv','--nohome='+nh,'--reach-vtables'],capture_output=True,text=True)
    v='NOT_LISTED'
    for l in p.stdout.splitlines():
        f=l.split('\t')
        if f and f[-1]==g: v=f[0]+'/'+(f[1] if len(f)>1 else ''); break
    out.write(f'{a}\t{g}\t{em}\t{k}\t{v}\n'); out.flush()
    os.remove(o)
