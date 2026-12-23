"""leafeqpre.py kNN HEADOBJ NEWOBJ [ADDR..]: every row's HEAD object against the new one with the HAND.tsv map, as respell_batch proves it (objeq_rename is not tried); LFAIL = the builder would leave the row"""
import subprocess,sys,os,glob
B='LANEROOT/p9_b6/'; k,hd,nd=sys.argv[1:4]; only=sys.argv[4:]
T=B+'wt2/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/'; CO=os.path.dirname(os.path.dirname(T))
H=[l.split('\t') for l in open(B+k+'/HAND.tsv').read().split('\n')[1:] if l.count('\t')>2]; n=0
rows=only or sorted(os.path.basename(f)[:8] for f in glob.glob(B+k+'/thin/*.cpp')); f=f'SCRATCH'
KP={}; KS={}
for l in open(B+k+'/KIT.tsv').read().split('\n')[1:]:
    q=l.split('\t')
    if len(q)>6 and q[2]=='self': KS[q[0]]=q[5]
    if len(q)>6 and q[2]=='binder':
        for a in q[6].split(','): KP.setdefault(a.strip(),{}).setdefault(q[0],set()).add(q[5])
def auto(a,hs):   # the pairs the builder takes from KIT.tsv by itself (old name from the census cache)
    f=sorted(glob.glob(B+'census/cache/'+a+'.*.tsv'),key=os.path.getmtime); have={h[1] for h in hs}; o=''
    for l in (open(f[-1],encoding='utf-8') if f else ()):
        q=l.rstrip('\n').split('\t')
        if len(q)>1 and q[1] in KP.get(a,{}) and q[0] not in have and len(KP[a][q[1]])==1 and '?A0x' not in next(iter(KP[a][q[1]])): have.add(q[0]); o+=q[0]+'\t'+next(iter(KP[a][q[1]]))+'\n'
    return o
for a in rows:
    hs=[h for h in H if h[0]==a]; s=[h for h in hs if h[3].strip()==a]; ho,no=f'{hd}/{a}.obj',f'{nd}/{a}.obj'
    if not s:
        q=[l.split('\t')[1] for l in open(B+'wt3/rebuild/oracles/self_symbols.tsv') if l.startswith(a)]
        if not q: print('LOOK',a,'no self line in HAND or self_symbols'); continue
        leaf=(q[0],KS.get(a,q[0]))
    else: leaf=(s[0][1],s[0][2])
    lm=subprocess.run(['python3',T+'lmap.py',ho,no],capture_output=True,text=True).stdout
    open(f,'w').write('old\tnew\n'+''.join(f'{h[1]}\t{h[2]}\n' for h in hs if h[3].strip()!=a)+auto(a,hs)+lm)
    r=subprocess.run(['python3',T+'leafeq.py','--retail-addr',a,ho,no,leaf[0],leaf[1],f],capture_output=True,text=True)
    if r.returncode: n+=1; print('LFAIL',a,(r.stdout+r.stderr).strip()[-300:].replace('\n',' | '))
print('leafeqpre',k,len(rows),'rows',n,'fail')
