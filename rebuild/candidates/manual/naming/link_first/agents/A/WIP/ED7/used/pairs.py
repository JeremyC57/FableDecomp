"""pairs.py KIT OBJDIR [ROW..] : per (row, home) of KITS.tsv the copy in the trial object: word of Fable.exe compare, and how the object reaches the home if the copy is gone (a reference to a name bound to the home)"""
import sys,os,csv; A=sys.argv[1:]; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']+'/used'); from scan import *
P=[(r['row'],h) for r in csv.DictReader(open(K7+'used/KITS.tsv'),delimiter='\t') if r['kit']==A[0] for h in r['pairs'].split()]
bad=0
for a,h in P:
    p='%s/%s.obj'%(A[1],a)
    if A[2:] and a not in A[2:] or not os.path.exists(p): continue
    o=Ob(p); ns=[f for f in o.fn if h in T.get(f,())]; rs=sorted({o.sy[i][0] for s in o.sec.values() for _,i,_t in s[2] if h in T.get(ah(o.sy[i][0]),())})
    own=next((x for x,(k,v,c) in o.fn.items() if len(o.code(x)[0])>=5 and compare(o,x,a)[0]=='equal'),None); print(a,'own equal' if own else 'OWN NOT EQUAL',h,[(compare(o,f,h)[0],f[:70]) for f in ns] or ('gone; refers to it: %s'%rs))
