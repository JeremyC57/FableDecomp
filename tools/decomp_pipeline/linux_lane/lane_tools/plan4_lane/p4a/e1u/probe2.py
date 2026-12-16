# probe2.py : regrade the 117 NOT_LISTED E1 copies with pk_all, once as grade.py ran it (no --leaf) and once with the row's own // Leaf:
import os,sys,subprocess,re
S=os.environ['S']; W=S+'/wt_p4a6'; os.chdir(W)
LT='tools/decomp_pipeline/linux_lane/lane_tools'
ps=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); ent={}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv=dict(re.findall(r"(\w+) = '([^']*)'", blk))
    if 'Address' in kv: ent[kv['Address'].lower().replace('0x','').zfill(8)]=kv
rows=[l.rstrip('\n').split('\t') for l in open(S+'/p4a/e1u/probe.tsv')]
rp=S+'/p4a/e1u/probe2.tsv'; done={l.split('\t')[0] for l in open(rp)} if os.path.exists(rp) else set(); out=open(rp,'a')
def pk(o,em,nh,g,extra):
    p=subprocess.run([sys.executable,'-I','-B',LT+'/pk_all/pk_all.py',o,em,'--tsv','--nohome='+nh,'--reach-vtables']+extra,capture_output=True,text=True)
    lf=re.search(r'^# leaf (\S+)',p.stdout,re.M); v='NOT_LISTED'
    for l in p.stdout.splitlines():
        f=l.split('\t')
        if f and f[-1]==g: v=f[0]+'/'+f[1]; break
    return (lf.group(1) if lf else '-'), v
for r in rows:
    a,g,em,k=r[:4]; leaf=r[7] if len(r)>7 else ''
    if a in done: continue
    kv=ent[em]; o=S+f'/p4a/e1u/obj/{em}.obj'
    fl=[f for f in kv.get('CompilerFlags','').split() if f not in ('/O2','/Oy','/W3')]
    rr=subprocess.run([sys.executable,'-I',LT+'/c32x/fx/cc.py','rebuild/src/compiled/'+kv['Source'],o]+fl,capture_output=True,text=True,timeout=300)
    if rr.returncode or not os.path.exists(o): out.write(f'{a}\t{g}\t{em}\tCOMPILE_FAIL\n'); out.flush(); continue
    nh=S+'/p4a/e1u/nh2.tsv'; open(nh,'w').write(f'{g}\taddr:{a}\te1m\n')
    l0,v0=pk(o,em,nh,g,[])
    l1,v1=pk(o,em,nh,g,['--leaf='+leaf] if leaf else [])
    out.write('\t'.join([a,g,em,leaf,l0,v0,l1,v1])+'\n'); out.flush(); os.remove(o)
