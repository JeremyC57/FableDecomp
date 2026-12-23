# spl.py KDIR.. : addresses with one name at HEAD that get a second one by the kit's HAND.tsv (SR28's spl.py on my lists)
import sys; KK_=sys.argv[1:]; sys.argv=['x','kc4']
src=open('LANEROOT/p9_b7/tools2/closes.py').read(); i=src.index('for k in sys.argv[1:]:'); exec(src[:i])
for k in KK_:
    ch={}; T=set(); SF={}
    for l in open('LANEROOT/p9_b7/%s/HAND.tsv'%k).read().split('\n')[1:]:
        q=l.split('\t')
        if len(q)<4 or q[1]==q[2]: continue
        T.add(q[3])
        if q[0]==q[3]: SF[q[3]]=NA(q[2])
        else: ch[(q[0],NA(q[1]),q[3])]=NA(q[2])
    bad=0
    for t in sorted(T):
        n0={s for o,s in N0.get(t,())}; S=[(o,SF[t] if o==t and t in SF else ch.get((o,s,t),s)) for o,s in N0.get(t,())]; n1={s for o,s in S}|({SF[t]} if t in SF else set())|{v for (o,s,tt),v in ch.items() if tt==t}
        if len(n1)>1 and len(n0)<=1: bad+=1; print('SPLIT',k,t,'HEAD',[x[:80] for x in n0],'after',[(s[:80],[o for o,s2 in S if s2==s][:4]) for s in n1])
        elif len(n1)>len(n0): print('MORE ',k,t,len(n0),'->',len(n1),[s[:80] for s in n1-n0])
    print('== spl',k,len(T),'targets,',bad,'newly split')
