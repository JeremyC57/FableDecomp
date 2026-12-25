# readme_d1.py: README draft of C_DEL1_1 from its inputs -> readme_d1.md (placeholders as in the other drafts)
import os,re,csv
L=os.environ['L'];os.chdir(os.environ['W']);I=L+'/in/C_DEL1_1/'
H={};R=open(I+'rows.txt').read().split()
for l in open(I+'HAND.tsv').read().splitlines()[1:]:
    q=l.split('\t'); 
    if q[0]==q[3]: H[q[0]]=(q[1],q[2])
F={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open(L+'/nv/ed/C_DEL1_1.facts')}
PD={}
for s,f in (('Ego_r','egor_pdb_names'),('FableWin','fablewin_pdb_names'),('Ego_d','egod_carved_names')):
    for l in open(f'ghidra_out/{f}.tsv',errors='replace'):
        for w in l.rstrip('\n').split('\t'):
            if w.startswith('?'): PD.setdefault(w,set()).add(s)
up=lambda a:'0x'+a.upper()
S={l.split('\t')[0]:l.split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv')}
inc={}
for r in R:
    t=open(f'{I}src/{r}.cpp').read() if os.path.exists(f'{I}src/{r}.cpp') else ''
    m=re.search(r'^#include "\.\./src/compiled/.*_([0-9a-f]{8})\.cpp"',t,re.M)
    if m: inc[r]=m[1]
thin=sorted(inc); par=sorted(set(inc.values())&set(R)); own=[r for r in R if r not in inc and r not in par]
o=lambda n:', '.join(x for x in('Ego_r','FableWin','Ego_d') if x in PD.get(n,())) or '-'
rows=[]
for r in thin:
    old,new=H.get(r,('unchanged',None)); n=new or (S.get(r) or '')
    e='-'
    if n.startswith('??_G'): e=o('??_E'+n[4:])
    rows.append(f"| {up(r)} | `{old}` | `{n}` | {o(n)} | {e} | {up(inc[r])} |")

import glob
def nm0(r):
    x=S.get(r)
    if not x:
        m=re.search(r'^// Leaf:\s*(\S+)',open(glob.glob(f'rebuild/src/compiled/*/*/*_{r}.cpp')[0],errors='replace').read(),re.M); x=m[1] if m else ''
    return x
def nn(r): return H.get(r,('',''))[1] or nm0(r)
rows=[]
for r in thin:
    old=H.get(r,('',''))[0]; n=nn(r); e=o('??_E'+n[4:]) if n.startswith('??_G') else '-'
    rows.append(f"| {up(r)} | {'`'+old+'`' if old else 'the same'} | `{n}` | {o(n)} | {e} | {up(inc[r])} |")
T='\n'.join(rows)
gd=[r for r in thin if nn(r).startswith('??_G')]; dt=[r for r in thin if nn(r).startswith('??1C')]; tm=[r for r in thin if r not in gd and r not in dt]
hc=[l.split('\t')[0] for l in open(I+'HOME_CHANGE.tsv').read().splitlines()[1:]]
nop=[r for r in thin+own if o(nn(r))=='-']; onep=[r for r in thin+own if o(nn(r)) in('Ego_r','FableWin','Ego_d')]
J=lambda x:', '.join(map(up,x))
W0={'0044c3aa':'a local base class and string','0045647d':'its own `std::vector`, vector map and sound map','004564b5':'its own vector map and `CSoundMap`; the class itself stays local, because `engine/CRegionDef.h` has the sound map as bytes','004de8c2':'its own `std::vector` and base class','004e06c3':'its own base class, string and vector','004e0860':'its own `std::map` and base class','007156b0':'its own list','0073fea0':'its own string and filter classes','007b2db0':'its own deque','007b7bc0':'its own list, vector and definition pointer','007eebe0':'its own `CTCBase` and definition pointer','0084aee0':'none; a size setting for the base class and the declaration of the hand-written destructor come in','008ec850':'its own `CTCBase` and definition pointer','009380e0':'its own string and filter classes','009381b0':'its own string and filter classes'}
P='\n'.join(f"| {up(r)} | {W0[r]} | {J([a for a in thin if inc[a]==r])} |" for r in par)
D=open(L+'/tools/readme_d1.tpl').read()
for k,v in dict(NGD=len(gd),NR=len(R),NT=len(thin),NP=len(par),NO=len(own),NHC=len(hc),HCL=J(hc),NOP=J(nop),ONEP=J(onep),PTAB=P,TTAB=T,NDT=len(dt)).items(): D=D.replace('{'+k+'}',str(v))
open(L+'/readme_del1.md','w').write(D); print(len(R),len(gd),'dd',len(dt),'dt',len(tm),'tmpl',tm,'nop',nop,'one',len(onep),re.findall(r'\{[A-Z]+\}',D))
