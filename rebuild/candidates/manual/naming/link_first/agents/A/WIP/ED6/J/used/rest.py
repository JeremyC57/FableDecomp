"""rest.py LIST OUT : the pairs of PAIRS.tsv whose name has lost its home ('no home now') compared with the December home all the same; and the names without an address that the own function of each object reaches"""
import sys,os,csv; X=sys.argv[1:]; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']); sys.path.insert(0,os.environ['KEEP']+'/used'); import scan; from scan import *
rows=open(X[0]).read().split(); rs=set(rows); SC=list(csv.DictReader(open(X[1],encoding='latin1'),delimiter='\t',quoting=csv.QUOTE_NONE)); OD=L7+'w/used/obj/'; c=collections.Counter(); O={}
def ob(a):
    if a not in O: O.clear(); o=Ob(OD+a+'.obj'); own=LEAF.get(a); own=own if own in o.fn else next((x for x,(k,v,c_) in o.fn.items() if c_==2 and len(o.code(x)[0])>=5 and compare(o,x,a)[0]!='differs'),None); O[a]=(o,own,o.reach(own) if own in o.fn else {})
    return O[a]
print('## no home now'); 
for r in SC:
    if r['state']!='no home now': continue
    o,own,s=ob(r['row']); n=ah(r['function_RS4']); u='used' if o.fn[n][0] in s else 'not used'; q=compare(o,n,r['home']); c[u,q[0],bool(T.get(n))]+=1
    if u=='used' and q[0]!='equal': print(r['home'],r['row'],u,q[0],q[1][:160],'now',sorted(T.get(n,())),n[:110])
print(c); print('## open names'); N_=collections.defaultdict(set)
for a in rows:
    o,own,s=ob(a)
    for k in s:
        for off,i,t in o.sec[k][2]:
            n,v,sc,cl=o.sy[i]
            if sc==0 and cl==2 and not T.get(ah(n)) and ah(n) not in o.fn: N_[n].add(a)
for n,A in sorted(N_.items(),key=lambda x:-len(x[1])): print(len(A),n[:150],sorted(A)[:3])
