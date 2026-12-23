"""check20.py: 20 random cases per rule against Fable.exe, by a second route (RTTI names of tables, operands in the retail bytes), and a wrong answer that must be found"""
import sys; sys.argv=['x']
import random,struct,pickle
from decide_calls import *
from copies import pe
import tabs
from varusers import V
random.seed(5)
import bisect
from shared_auto import starts
def imms(a,n=0x60):
    i=bisect.bisect_right(starts,int(a,16)); n=min(n,starts[i]-int(a,16)) if i<len(starts) else n
    r=pe.read(int(a,16),n); return [struct.unpack_from('<I',r,i)[0] for i in range(len(r)-3)]
A={ (int(k,16) if isinstance(k,str) else k):v for k,v in tabs.A.items()}
def rtti(t): return A.get(t,[None])[0]
def show(rule,cases,f,wrong):
    s=random.sample(cases,min(20,len(cases))); ok=[c for c in s if f(*c)]; bad=[c for c in s if not f(*c)]
    w=sum(f(*wrong(c)) for c in s)
    print('%s: %d of %d held; wrong answers accepted: %d of %d'%(rule,len(ok),len(s),w,len(s)),bad[:4])
# A: own destructors: the called destructor stores the table whose RTTI class is X
c=[]
for i in Q:
    if (D[i][1]=='own destructors' and Q[i][3]<"00c00000"):
        m=re.match(r'\?\?1(\w+)@',D[i][3] or Q[i][5]); 
        if m: c.append((Q[i][3],m.group(1)))
def fa(a,X):
    t=[rtti(v) for v in imms(a,0x30) if rtti(v)]
    return bool(t) and re.match(r'\?\?_7%s@'%X,t[0]) is not None
c=sorted(set(c)); has=[x for x in c if any(rtti(v) for v in imms(x[0],0x30))]; print('destructors that store a named table:',len(has),'of',len(c))
show('own destructors',has,fa,lambda x:(x[0],'CWrong'))
# B: pointer tables: the operand in retail is the table whose RTTI is the typed name
c=[]
si=collections.defaultdict(set)
for i in Q:
    if D[i][1]=='pointer tables':
        for s in SI[i]: si[s[3]].add((s[2],s[1]))
for a,v in IP.items():
    if v[0]=='auto':
        for o,n in v[2].items():
            for x,t in si.get(a,()):
                if x==o: c.append((int(t,16),n))
show('pointer tables (table address -> typed name)',c,lambda t,n: rtti(t)==n,lambda x:(x[0],x[1].replace('@@@@6B@','X@@@@6B@')))
# C: thin rows: retail's bytes hold the address of the variable
c=[]
for v in V:
    o=THIN[v[0]]
    for b in (o[2] or {}):
        if ('thin',b) in PV and b>='01210000': c.append((b,int(v[0],16)))
def holds_(b,va):
    n=[x for x in imms(b,0x60)]; return va in n
show('thin rows (operand = the variable)',c,holds_,lambda x:(x[0],x[1]+0x1000))
# D: shared deleting destructors: named after RTTI table slot
c=[]
for n,_,r in SH:
    for a in r:
        s=rowstate(a,n)
        if s[0]=='auto' and s[1].startswith('??_G'):
            c.append((a,s[1]))
print('real ??_G names:',len(c))
bad=[x for x in has if not fa(*x)]; print('all of them:',len(has)-len(bad),'of',len(has))
from shared_auto import xr
for a,X in bad: print(a,X,selfn[a][:60],[rtti(v)[:60] for v in imms(a,0x30) if rtti(v)],[selfn.get(x,'')[:50] for x,_ in xr(a)[0]][:4])
