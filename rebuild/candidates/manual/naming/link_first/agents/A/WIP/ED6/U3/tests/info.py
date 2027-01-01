"""info.py ROW.. : for the test writer: the own function, the open names with their addresses, the copies with a home (X = can be called), cured ones marked"""
import sys,os; S0=os.environ['S']; A=sys.argv[1:]; sys.argv=sys.argv[:1]; sys.path.insert(0,S0+'/keep/ED6/U3/tests'); from scan import *
cur={}; on=False
for l in open(S0+'/keep/ED6/U3/cmphead.txt'):
    if l.startswith('##'): on='CURED' in l
    elif on and l.startswith('   '): cur.setdefault(l.split()[0],set()).add(l.split()[1])
for a in A:
    o=Ob(S0+'/lanes/ED2/n1/w/U3A/on/obj/%s.obj'%a); print('#####',a,LEAF.get(a,'?')[:150]); und=sorted({o.sy[i][0] for s in o.sec.values() if s[0].startswith('.text') for _,i,_t in s[2] if o.sy[i][2]==0})
    for u in und: print('  open',sorted(T.get(ah(u),['-']))[0],u[:130])
    for f in o.fn:
        h=sorted(T.get(f,()))
        if h and set(h)&cur.get(a,set()): print('  CURED',h[0],len(o.code(f)[0]),f[:150])
