# port_pairs.py ADDR... : for each port row: HEAD self (census), new self (Leaf-prefix / R7 canonical match in the new object), the leaf's
# callee pairs by relocation offset, then leafeq. Appends HAND lines (owner old new target) to HAND_port.tsv and a verdict line.
import os,sys,re,subprocess,glob
S=os.environ['S']; D=S+'/p4b/r7fix12'; LT='tools/decomp_pipeline/linux_lane/lane_tools'; CO=LT+'/coordinator'; KT=CO+'/kit'
sys.path.insert(0,CO); from objeq_rename import coff
sys.path.insert(0,LT+'/naming_batch'); import census_pairs as C
var={l.split('\t')[0]: l.rstrip('\n').split('\t') for l in open(S+'/p4b/r7/R7_VARIANTS.tsv')}
P={}
for a in sys.argv[1:]:
    f0=glob.glob(f'rebuild/src/compiled/{a[:2]}/{a[2:4]}/*_{a}.cpp')[0]
    r0=C.pairs_of_text(S+'/census/cache',a,subprocess.run(['git','show','HEAD:'+f0],capture_output=True).stdout)
    if r0: P[a],P[a+'#self']=r0
tab={}
for l in open('rebuild/oracles/reloc_bindings.tsv'):
    q=l.rstrip('\n').split('\t')
    if len(q)>2: tab.setdefault((q[2],q[0]),q[1])
census={a:dict(P[a]) for a in sys.argv[1:] if a in P}
hf=open(D+'/HAND_port.tsv','a'); vf=open(D+'/verdicts_port.tsv','a')
for a in sys.argv[1:]:
    ho,no=D+'/headobj/%s.obj'%a,D+'/newobj/%s.obj'%a
    hsec,hsy=coff(ho); nsec,nsy=coff(no)
    fn=lambda secs,syms: sorted({s['name'] for s in syms.values() if s['sec']>0 and s['name'].startswith('?')})
    old=P.get(a+'#self')
    f=glob.glob(f'rebuild/src/compiled/{a[:2]}/{a[2:4]}/*_{a}.cpp')[0]
    lf=re.search(r'^// Leaf:\s*(\S+)',open(f,encoding='utf-8').read(),re.M).group(1)
    nf=fn(nsec,nsy); cand=[x for x in nf if x==lf] or [x for x in nf if x.startswith(lf)]
    if a in var and var[a][2] in nf: cand=[var[a][2]]
    if len(cand)!=1:
        # same member name + same class template args up to the first '@@' scope
        m=re.match(r'(\?\?A|\?[A-Za-z_]+)@', old or '')
        cand2=[x for x in nf if m and x.startswith(m.group(0)) and ('??A' in x or 'equal_range' in x)]
        cand=cand2 if len(cand2)==1 else cand
    if len(cand)!=1: vf.write('%s\tNOSELF\t%d cands\n'%(a,len(cand))); print(a,'NOSELF',cand[:4]); continue
    new=cand[0]
    def rl(secs,syms,leaf):
        d=[s for s in syms.values() if s['name']==leaf and s['sec']>0][0]; s=secs[d['sec']-1]
        return {off:syms[i]['name'] for off,i,ty in s['rel']}
    r1,r2=rl(hsec,hsy,old),rl(nsec,nsy,new)
    pairs=sorted({(r1[k],r2[k]) for k in r1 if k in r2 and r1[k]!=r2[k] and r1[k]!=old})
    mf=D+'/maps/%s.leafmap'%a; lm=subprocess.run(['python3',KT+'/lmap.py',ho,no],capture_output=True,text=True).stdout
    open(mf,'w').write('old\tnew\n'+''.join('%s\t%s\n'%p for p in pairs)+lm)
    r=subprocess.run(['python3',KT+'/leafeq.py',ho,no,old,new,mf],capture_output=True,text=True)
    v='LEAFEQ_PASS' if r.returncode==0 else 'LEAFEQ_FAIL'
    tg={x:census[a].get(x,'?') for x,_ in pairs}
    vf.write('%s\t%s\t%d\t%s\t%s\n'%(a,v,len(pairs),old==new,(r.stdout.strip().splitlines() or [''])[-1][:200]))
    print(a,v,'pairs',len(pairs),'self changed',old!=new, (r.stdout.strip().splitlines() or [''])[-1][:200])
    for x,y in pairs: print('   CP',tg[x],x[:90],'\n      ->',y[:200])
    if v=='LEAFEQ_PASS':
        if old!=new: hf.write('%s\t%s\t%s\t%s\n'%(a,old,new,a))
        for x,y in pairs: hf.write('%s\t%s\t%s\t%s\n'%(a,x,y,tg[x]))
