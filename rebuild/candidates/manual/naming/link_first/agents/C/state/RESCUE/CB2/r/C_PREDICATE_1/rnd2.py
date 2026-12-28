from rnd import *
b=dict(r2=0,r4=0)
V={'two':b,'two_c':dict(b,cs='own+3'),'two_noanon':dict(b,anon=0),'two_noctor':dict(b,ctor=0),'two_c34':dict(b,cs='5:4,5'),'two_nodA':dict(b,eA=0)}
J=[]
for n,o in V.items():
    for a in A:
        o2=dict(o); k=K[a]
        if o2.get('cs')=='own+3': o2['cs']=sorted({3,k})
        elif o2.get('cs')=='5:4,5':
            if k!=5: continue
            o2['cs']=[4,5]
        J.append((n,a,text(a,**o2),F0))
rep(J)
