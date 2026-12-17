# run.py ADDR : the contiguous run of same-object anchors around ADDR (global anchor order), its span, and Adopt-shaped copies inside it
import json,collections,sys,bisect
exec(open('span.py').read().split('starts=sorted')[0].replace("for o in sys.argv[1:]",""))
allan=sorted((x,o) for o,l in an.items() for x in l); ks=[x for x,_ in allan]
starts=sorted(int(k,16) for k in r)
for A in sys.argv[1:]:
    x=int(A,16); i=bisect.bisect_left(ks,x); o=allan[i][1]
    lo=i-1
    while lo>0 and allan[lo-1][1]==o: lo-=1
    hi=i
    while hi+1<len(allan) and allan[hi+1][1]==o: hi+=1
    L,H=allan[lo][0],allan[hi][0]; prevo=allan[lo-1]; nexto=allan[hi+1]
    hits=[s for s in starts if prevo[0]<s<nexto[0] and rd(s,len(body))==body]
    print(A,o,'%08x-%08x'%(L,H),'prev %08x %s next %08x %s'%(prevo[0],prevo[1],nexto[0],nexto[1]),' '.join('%08x'%h for h in hits))
