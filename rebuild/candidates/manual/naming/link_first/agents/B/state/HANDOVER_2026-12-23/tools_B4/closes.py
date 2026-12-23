# closes.py KDIR.. : SR28's closes.py over KDIR/HAND.tsv
# closes.py KIT.. : B7's closes.py over ORIG_OPEN/<KIT>_lines.tsv: which addresses of OPEN.tsv have one name only after the kit
import re,sys,os; KK_=sys.argv[1:]
src=open('LANEROOT/p9_b7/tools2/closes.py').read()
i=src.index('for k in sys.argv[1:]:'); exec(src[:i])
for k in KK_:
    ch={}; touched=set()
    for l in open('LANEROOT/p9_b4/'+k+'/HAND.tsv').read().split('\n'):
        q=l.split('\t')
        if len(q)<4 or q[1]==q[2]: continue
        ch[(q[0],NA(q[1]),q[3].strip())]=NA(q[2]); touched.add(q[3].strip())
    allt=touched
    C=[];L=[]
    for t in sorted(allt&set(O)):
        S={(o,ch.get((o,s,t),s)) for o,s in N0.get(t,())}; n={s for o,s in S}
        if len(n)==1: C.append(t)
        else:
            rest={}; [rest.setdefault(s,[]).append(o) for o,s in S]
            L.append(t+'('+' / '.join(','.join(sorted(v)[:3])+' '+s[:60] for s,v in sorted(rest.items(),key=lambda x:len(x[1]))[:3])+')')
    X=[]
    for t in sorted(allt-set(O)):
        S0={s for o,s in N0.get(t,())}; S={ch.get((o,s,t),s) for o,s in N0.get(t,())}
        if len(S0)>1 and len(S)==1: X.append(t)
    print(k,'also closed, not on the list',len(X),' '.join(X))
    print(k,'closes',len(C),' '.join(C)); print('  touched, still split',len(L),'\n   '.join(L))
