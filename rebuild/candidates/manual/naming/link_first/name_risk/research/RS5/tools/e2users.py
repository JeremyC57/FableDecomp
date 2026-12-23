import sys; sys.argv=['x']
import re,pickle,glob,os,struct,bisect
from callcls import *
from shared_auto import calls,starts
sys.path.insert(0,glob.glob(W+'/tools/**/gen',recursive=True)[0])
import pdbdata
from copies import pe
P=ME+'/work/pdbvars.pkl'
if not os.path.exists(P):
    R={}
    for f in glob.glob(S+'/pdb/**/*.pdb',recursive=True):
        if 'Ego' in f or 'Fable' in f: R[os.path.basename(f)]={k:sorted(v) for k,v in pdbdata.Pdb(f).vars.items()}
    pickle.dump(R,open(P,'wb'))
R=pickle.load(open(P,'rb')); print({k:len(v) for k,v in R.items()})
D=open(S+'/dl/game/Fable The Lost Chapters/Fable.exe','rb').read()
def users(va):
    b=struct.pack('<I',va); p=-1; s=[]
    while 1:
        p=D.find(b,p+1)
        if p<0 or p>0x1000000: break
        x=0x400000+p; k=bisect.bisect_right(starts,x)-1; f='%08x'%starts[k]
        if f not in s: s.append(f)
    return s
if __name__=='__main__':
    for q in F:
        if cat(q)!='E2': continue
        a=q[3]; r=pe.read(int(a,16),40)
        # address of the object: first imm in .data/.bss
        va=[struct.unpack_from('<I',r,i)[0] for i in range(1,30)]; va=[v for v in va if 0x01375000<=v<0x01440000]
        if not va: print(a,'?'); continue
        us=[u for v in sorted({va[0],va[0]-4}) for u in users(v)]; us=[u for u in dict.fromkeys(us) if u!=a]
        cl={M_ for u in us for M_ in re.findall(r'@(C\w+)@',selfn.get(u,''))[:1]}
        print(q[0],a,CA[int(q[0])][5],'%08x'%va[0],[(u,selfn.get(u,'')[:50]) for u in us[:5]])
        for c in list(cl)[:4]:
            n=[x for k in R for x in R[k] if re.match(r'\?\w+@%s@@2'%c,x)]; print('      ',c,sorted(set(n))[:8])
