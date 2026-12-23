"""copies.py KIT HOMES.txt : every pick-any copy of a home's symbol in the other rows' new objects (pf/KIT/o/*.n.obj) against the home's object, comdat_cmp"""
import os,sys,subprocess
S=os.environ['S'];k,hf=sys.argv[1:3];O=S+'/p9_b4/pf/'+k+'/o/';KD=S+'/codex_review/kits/'+k;LT=S+'/p9_b4/w2/tools/decomp_pipeline/linux_lane/lane_tools/coordinator'
sys.path.insert(0,LT); from objeq_rename import coff
own=dict(l.split('\t')[:2] for l in open(KD+'/OWNERS.tsv').read().splitlines()[1:])
for l in open(S+'/p9_b4/k10/leaves.tsv').read().splitlines():
    q=l.split('\t'); own.setdefault(q[0],q[2])
for l in open(KD+'/SELF_SYMBOLS.tsv').read().splitlines(): own[l.split('\t')[0]]=l.split('\t')[1]
for l in open(S+'/p9_b4/w2/rebuild/oracles/self_symbols.tsv',encoding='utf-8'):   # bound homes keep HEAD's self
    q=l.rstrip('\n').split('\t'); len(q)>1 and own.setdefault(q[0],q[1])
import re; NZ=lambda n: re.sub(r'\?A0x[0-9a-f]{8}','?A0x',n)   # the hash is the compiled file's own
rows=open(KD+'/rows.txt').read().split(); d={a:{NZ(x['name']) for x in coff(O+a+'.n.obj')[1].values() if x['sec']>0 and x['cls']==2} for a in rows}; out=[];bad=0
for h in open(hf).read().split():
    if h not in own:   # full name on the Leaf line, no self line
        import glob,re; own[h]=re.search(r'// Leaf: *(\?\S+)',open(glob.glob(S+'/p9_b4/w2/rebuild/src/compiled/%s/*/*_%s.cpp'%(h[:2],h))[0],encoding='latin-1').read()).group(1)
    ho=O+h+'.n.obj' if h in rows else S+'/p9_b4/k10/g/%s_h/%s.obj'%(h,h)
    if not os.path.exists(ho): ho=S+'/p9_b4/lh/w/%s_H/%s.obj'%(h,h)
    for a in rows:
        if a!=h and NZ(own[h]) in d[a]:
            sp=lambda o: ([x['name'] for x in coff(o)[1].values() if x['sec']>0 and x['cls']==2 and NZ(x['name'])==NZ(own[h])] or [own[h]])[0]; r=subprocess.run(['python3',LT+'/kit/comdat_cmp.py',sp(ho),ho,O+a+'.n.obj']+['--norm-anon']+(['--sym-b='+sp(O+a+'.n.obj')] if 'A0x' in own[h] else []),capture_output=True,text=True).stdout.strip().split('\n')[-1]
            bad+=not r.startswith('IDENTICAL'); out.append('%s %s %s %s'%(h,a,r[:160],own[h]))
out.append('COPIES %d, %d not IDENTICAL'%(len(out),bad)); print(out[-1]); open(KD+'/logs/copies.txt','w').write('home copy_in verdict symbol\n'+'\n'.join(out)+'\n')
