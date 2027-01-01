"""unit.py OBJ LO HI : every function of the object against the landed rows of the address range (by name, else by bytes)"""
import sys,os; AA=sys.argv[1:]; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']+'/used'); from scan import *
A=sorted(a for a in C() if AA[1]<=a<AA[2]); o=Ob(AA[0]); got={}
for f in sorted(o.fn,key=lambda f:(o.fn[f][0],o.fn[f][1])):
    h=[a for a in T.get(f,()) if a in A]; r=[(a,compare(o,f,a)) for a in h]; 
    for a,(s,w) in r: got[a]=s
    print('  %-26s %5d cl%d %s'%(f[:26],len(o.code(f)[0]),o.fn[f][2],'; '.join('%s %s %s'%(a,s,w[:200] if s!='equal' else '') for a,(s,w) in r) or 'no row'))
print('rows equal',sum(s=='equal' for s in got.values()),'of',len(A),'missing',[a for a in A if got.get(a)!='equal'])
