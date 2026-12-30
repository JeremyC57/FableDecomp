# vtpre.sh KIT: before the build: compiles every row of in/KIT and compares its class tables with HEAD's (vtgate2 + vtbetter), as gate step 6 does. -> nv/vtp/KIT.txt
K=$1; source SCRATCH/lanes/CB3/ht.sh; O=$L/nv/vtp/$K; T=$O/t; mkdir -p $O/h $O/n $T/rebuild; R=$L/nv/vtp/$K.txt; : > $R
W0=$W; for x in BASE ghidra_out tools; do ln -sfn $L/ht/$x $T/$x; done; cp -as $L/ht/rebuild/include $L/ht/rebuild/src $L/ht/rebuild/oracles $L/ht/rebuild/manifest $T/rebuild/ 2>/dev/null
[ -d $L/in/$K/hdr ] && (cd $L/in/$K/hdr; find . -name '*.h' | while read f; do d=$T/rebuild/include/engine/${f#./}; [ -e "$d" ] || d=$(find $T/rebuild/include -path "*/${f#./}" -not -path "*/_quarantine/*" | head -1); [ -z "$d" ] && d=$T/rebuild/include/engine/${f#./}; rm -f "${d:?}"; cp $f $d; done)
W=$L/ht python3 - $K $T $O <<'P'
import os,sys,re,subprocess
L=os.environ['L'];LT=os.environ['LT']; os.chdir(L+'/ht'); sys.path[:0]=[LT+'/naming_batch']; import census_pairs as CP
K,T,O=sys.argv[1:4]; ent=CP.catalog('.'); I=L+'/in/'+K+'/'
rows=[r.strip() for r in open(I+'rows.txt') if r.strip()]
CE={q[0]:q[3] for q in (l.rstrip('\n').split('\t') for l in (open(I+'CATALOG_EDITS.tsv') if os.path.exists(I+'CATALOG_EDITS.tsv') else [])) if len(q)>3 and q[1]=='CompilerFlags'}   # the kit's own flags
for r in rows:
    d=T+'/rebuild/src/compiled/'+ent[r]['Source']; s=I+'src/'+r+'.cpp'
    if os.path.exists(s): os.path.lexists(d) and os.remove(d); open(d,'w').write(open(s).read())
def cc(tree,r,o):
    subprocess.run(['timeout','90','nice','-n','10','python3','-I',LT+'/c32x/fx/cc.py','rebuild/src/compiled/'+ent[r]['Source'],o]+[f for f in ((CE.get(r) if tree==T else None) or ent[r].get('CompilerFlags') or '').split() if f not in('none','(none)')],capture_output=True,cwd=tree,env=dict(os.environ,FABLE_ROOT=tree,W=tree,C32X_CC_TIMEOUT='80'))
hs={}
for l in open(I+'HAND.tsv'):
    q=l.rstrip('\n').split('\t')
    if len(q)>3 and q[0]==q[3]: hs[q[0]]=q[2]
ex=O+'/extra.tsv'; open(ex,'w').write(''.join(f'{a}\t{s}\n' for a,s in hs.items()))
G=os.environ['S']+'/wt_cb3_t'
hb=O+'/hb.tsv'; open(hb,'w').write(open(L+'/ht/rebuild/oracles/reloc_bindings.tsv').read()) if os.path.exists(L+'/ht/rebuild/oracles/reloc_bindings.tsv') else None
for r in rows:
    h=f'{O}/h/{r}.obj'; n=f'{O}/n/{r}.obj'
    for t,o in ((L+'/ht',h),(T,n)):
        if not os.path.exists(o) or o==n: cc(t,r,o)
    if not os.path.exists(n) or not os.path.exists(h): print(r,'NOOBJ',os.path.exists(h),os.path.exists(n),flush=True); continue
    out=[]
    for o,e in ((h,''),(n,ex)):
        p=subprocess.run(['python3','-B',LT+'/coordinator/vtgate2.py',o],capture_output=True,text=True,env=dict(os.environ,W=G,FABLE_ROOT=G,VTG_EXTRA=e)); open(o+'.vt','w').write(p.stdout); out.append(p.stdout)
    tb=[set(re.findall(r'(\?\?_7\S+) retail',x)) for x in out]; vg={tuple(l.split('\t')[:2]) for l in open(I+'VT_GONE.tsv')} if os.path.exists(I+'VT_GONE.tsv') else set()
    left=[x for x in tb[0]-tb[1] if (r,x) not in vg]
    if left: print(r,'GONE without a line in VT_GONE.tsv:',' '.join(left),flush=True)
    if out[1].rstrip().endswith('GATE2 OK'): print(r,'OK',flush=True); continue
    p=subprocess.run(['python3','-B',LT+'/coordinator/vtbetter.py',r,h+'.vt',n+'.vt'],capture_output=True,text=True,env=dict(os.environ,VTG_HEAD_BINDINGS=hb))
    print(r,'BETTER' if p.returncode==0 else 'STOP',p.stdout.strip().replace('\n',' || ')[:600],p.stderr[-200:],flush=True)
print('VTPREDONE',K)
P
