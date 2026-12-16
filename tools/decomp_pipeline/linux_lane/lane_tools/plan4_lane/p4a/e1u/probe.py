# probe.py : for each NOT_LISTED E1 address, compile its emitter at the tip (own catalog flags) and record what the object defines
import os,sys,subprocess,re
S=os.environ['S']; W=S+'/wt_p4a6'; os.chdir(W)
LT='tools/decomp_pipeline/linux_lane/lane_tools'
sys.path.insert(0,LT+'/coordinator'); from objeq_rename import coff
ps=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); ent={}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv=dict(re.findall(r"(\w+) = '([^']*)'", blk))
    if 'Address' in kv: ent[kv['Address'].lower().replace('0x','').zfill(8)]=kv
rows=[l.rstrip('\n').split('\t') for l in open('rebuild/candidates/manual/naming/plan3/out/E1_EMITTER_GRADES.tsv')][1:]
rows=[r for r in rows if r[4]=='NOT_LISTED']
rp=S+'/p4a/e1u/probe.tsv'; done={l.split('\t')[0] for l in open(rp)} if os.path.exists(rp) else set(); out=open(rp,'a')
for a,g,em,k,v in rows:
    if a in done: continue
    kv=ent.get(em)
    if not kv: out.write(f'{a}\t{g}\t{em}\t{k}\tNO_CATALOG\t\t\t\n'); out.flush(); continue
    o=S+f'/p4a/e1u/obj/{em}.obj'
    fl=[f for f in kv.get('CompilerFlags','').split() if f not in ('/O2','/Oy','/W3')]
    try: r=subprocess.run([sys.executable,'-I',LT+'/c32x/fx/cc.py','rebuild/src/compiled/'+kv['Source'],o]+fl,capture_output=True,text=True,timeout=200)
    except subprocess.TimeoutExpired: out.write(f'{a}\t{g}\t{em}\t{k}\tTIMEOUT\t\t\t\n'); out.flush(); continue
    if r.returncode or not os.path.exists(o): out.write(f'{a}\t{g}\t{em}\t{k}\tCOMPILE_FAIL\t\t\t\n'); out.flush(); continue
    secs,syms=coff(o); d=sorted({s['name'] for s in syms.values() if s['sec']>0})
    has='DEFINES_G' if g in d else 'NO_G'
    gs=[n for n in d if n.startswith('??_G') or n.startswith('??_E')]
    vs=[n for n in d if n.startswith('??_7')]
    leaf=re.search(r'^// Leaf:\s*(\S+)',open('rebuild/src/compiled/'+kv['Source'],errors='replace').read(),re.M)
    out.write('\t'.join([a,g,em,k,has,';'.join(gs),';'.join(vs),leaf.group(1) if leaf else ''])+'\n'); out.flush()
    os.remove(o)
