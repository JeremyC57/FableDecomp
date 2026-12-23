# refdiff.py KDIR... : new selves of the kit v every landed definer outside it (orphan cache), compiled from hw (HEAD text): DIFFERENT copies and who refers to them
import os,sys,subprocess,re,glob
from pathlib import Path
B='LANEROOT/p9_b7/'; H=B+'hw'; os.chdir(H); ks=sys.argv[1:]; sys.argv=['x']; exec(open(B+'tools/objdiff.py').read().split('(a,ua)')[0]); sys.path[:0]=[H+'/tools/decomp_pipeline']; import verify_and_land as V
CC=H+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/comdat_cmp.py'; OD=B+'defobj/'; os.makedirs(OD,exist_ok=True); e=V.env()
PS=open('rebuild/build_candidates.ps1',encoding='utf-8-sig',errors='replace').read(); D={}
for b in PS.split('[pscustomobject]@{')[1:]:
    g=lambda n:(re.search(r"\b%s = '([^']*)'"%n,b) or [0,''])[1]; D[g('Address')]=(g('Source'),[f for f in g('CompilerFlags').split() if f not in V.BASE_FLAGS],g('Compiler'))
def obj(a):
    o=Path(OD+a+'.obj')
    if not o.exists():
        s,fl,ts=D[a]; V.use_toolset(ts); F=V.BASE_FLAGS+fl; V.cl(['/nologo','/c']+F+V.row_defines(F)+['/Fo%s'%o,H+'/rebuild/src/compiled/'+s],e); V.use_toolset('')
    return str(o) if o.exists() else None
n={}
for x in os.scandir('LANEROOT/orphan_cache'):
    if x.name.endswith('.tsv'):
        a=x.name[:8]; m=x.stat().st_mtime
        if a not in n or m>n[a][0]: n[a]=(m,x.path)
N={}; OWN={}
for k in ks:
    L=[l.split('\t') for l in open(B+k+'/HAND.tsv').read().split('\n')[1:] if l]; OWN[k]={h[0] for h in L}
    for h in L:
        if h[0]==h[3]: N.setdefault(h[2],[]).append((k,h[0]))
DEFS={}
for a,(m,p) in n.items():
    for l in open(p,encoding='utf-8',errors='replace'):
        q,_,s=l.rstrip('\n').partition('\t')
        if q!='U' and s in N: DEFS.setdefault(s,set()).add(a)
for s,L in N.items():
    for k,h in L:
        ho=B+k+'/no/%s.obj'%h; c=0; bad=[]
        for a in sorted(DEFS.get(s,set())-OWN[k]-{h}):
            if a not in D: continue
            o=obj(a)
            if not o: bad.append(a+' NO_OBJECT'); continue
            r=subprocess.run(['python3',CC,s,o,ho],capture_output=True,text=True).stdout.strip().split('\n')[-1]; c+=1
            if r=='IDENTICAL': continue
            F,_=rd(o)
            if s not in F: bad.append(a+' gone'); continue
            ref=[f for f in F if f!=s and any(x[1]==s for x in F[f][2])]; bad.append('%s %s%s'%(a,r,' REF by '+' ; '.join(x[:90] for x in ref) if ref else ' unreferenced'))
        print(k,h,s[:80],'definers',c,'different',len(bad),flush=True)
        for b in bad: print('      ',b)
