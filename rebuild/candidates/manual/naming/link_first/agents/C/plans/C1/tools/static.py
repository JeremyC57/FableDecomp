"""static.py: group the copy-holding rows of each function by the source features that decide the copy's text (engine includes, FABLE_ opt-ins, local class models, optimize pragmas). No compile."""
import sys; sys.path.insert(0,__file__.rsplit('/',1)[0])
from rig import *
from collections import Counter,defaultdict
R=rows(); n=int(sys.argv[1]) if len(sys.argv)>1 else 12
def feat(a):
    if a not in CAT: return ('nocat',)
    t=source(a); t0=re.sub(r'//[^\n]*','',t)
    inc=re.findall(r'#\s*include\s*["<]([^">]+)',t0); d=re.findall(r'#\s*define\s+(FABLE_\w+)',t0)
    cl=re.findall(r'^\s*(?:class|struct)\s+(?:__declspec\(\w+\)\s*)?(\w+)\s*(?::[^{;]*)?\{',t0,re.M)
    op=re.findall(r'#\s*pragma\s+(optimize\([^)]*\))',t0)
    return inc,d,cl,op
for r in R[:n]:
    A=r[5].split(); I=Counter();D=Counter();L=Counter();P=Counter();fl=Counter()
    for a in A:
        f=feat(a)
        if f[0]=='nocat': I['NOCAT']+=1; continue
        I.update(set(f[0]));D.update(set(f[1]));L.update(set(f[2]));P.update(set(f[3]));fl[CAT[a][1]]+=1
    print('\n##',r[1][:90],r[2],len(A)); 
    for x,k in (('inc',I),('def',D),('local',L),('opt',P),('flags',fl)): print('  ',x,k.most_common(14))
