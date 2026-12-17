# pair_syms.py : per owner row, HEAD v new object symbols of _M_lower_bound / _M_upper_bound (node-base -> _Link_type), paired on the
# member + class prefix before the access letters; then objeq_rename (map + lmap). Resumable: verdicts.tsv keeps done rows.
import os, re, sys, subprocess
S=os.environ['S']; R=S+'/p4b/r7fix12'; ROOT=os.getcwd(); CO=ROOT+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator'; KT=CO+'/kit'
sys.path.insert(0, CO); from objeq_rename import coff
KEY=re.compile(r'^(\?_M_(?:lower|upper)_bound@\?\$_Rb_tree@.*@std@@)([A-Z][A-Z])E(PA.*)$')
done={l.split('\t')[0] for l in open(R+'/verdicts.tsv')} if os.path.exists(R+'/verdicts.tsv') else set()
vf=open(R+'/verdicts.tsv','a'); hand=open(R+'/HAND_raw.tsv','a')
def syms(p): return {s['name'] for s in coff(p)[1].values()}
for o in open(os.environ.get('OWNERS',R+'/l20.txt')).read().split():
    if o in done: continue
    ho, no = R+'/headobj/%s.obj'%o, R+'/newobj/%s.obj'%o
    hs, ns = syms(ho), syms(no)
    gone=[s for s in hs-ns if s.startswith('?_M_lower_bound@') or s.startswith('?_M_upper_bound@')]
    new=[s for s in ns-hs if s.startswith('?_M_lower_bound@') or s.startswith('?_M_upper_bound@')]
    other=sorted((hs^ns)-set(gone)-set(new))
    km={}
    for s in new:
        m=KEY.match(s); km.setdefault((m.group(1),m.group(2)) if m else s,[]).append(s)
    mp=[]; bad=[]
    for s in gone:
        m=KEY.match(s); k=(m.group(1),m.group(2)) if m else None
        c=km.get(k,[])
        if len(c)==1 and 'node_base' in m.group(3) and '_Rb_tree_node@' in c[0]: mp.append((s,c[0]))
        else: bad.append(s)
    if len(mp)!=len(new): bad.append('unpaired new %d'%(len(new)-len(mp)))
    mf=R+'/maps/%s.map'%o; os.makedirs(R+'/maps',exist_ok=True)
    lm=subprocess.run(['python3',KT+'/lmap.py',ho,no],capture_output=True,text=True).stdout
    open(mf,'w').write('old\tnew\n'+''.join('%s\t%s\n'%p for p in mp)+lm)
    r=subprocess.run(['python3',CO+'/objeq_rename.py',ho,no,mf],capture_output=True,text=True)
    v='OBJEQ' if r.returncode==0 else 'FAIL'
    if v=='OBJEQ' and not mp: v='IDENTICAL_EMPTY_MAP'
    vf.write('%s\t%s\t%d\t%s\t%s\n'%(o,v,len(mp),';'.join(bad)[:200],(r.stdout.strip().splitlines() or [''])[-1][:160] if v=='FAIL' else ('other-sym-diff:%d'%len(other) if other else '')))
    for a,b in mp: hand.write('%s\t%s\t%s\n'%(o,a,b))
    vf.flush(); hand.flush()
