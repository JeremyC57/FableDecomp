from plan_mine import *
import statistics as st
SC=[('two builders, order file',K,seqo(K),{},dict(mode='two',early=False)),
('swarm, order file',K,seqo(K),{},dict(early=False)),
('swarm, order file, joined',KJ,[k for k in seqo(KJ)],AL,dict(early=False)),
('swarm, C waves',KJ,wc,AL,{}),('swarm, this plan',KJ,mine,AL,{}),('swarm, this plan, not joined',K,[p for k in mine for p in KJ[k]['parts']],{},{})]
def table(tag,**kw):
    print('##',tag)
    for nm,KK,o,al,x in SC:
        a=dict(kw);a.update(x);r=run(KK,o,alias=al,**a);print('%-34s end %5.1f  M1 %5.1f  mean landing %5.1f'%(nm,r['end'],r['end1'],r['mean']))
table('central, one trial seat')
table('two trial seats',trials=2)
Q=dict(PAR);Q['strict']=0;table('tests of cure rows waived',p=Q)
Q=dict(PAR);Q['rebuild']=1.0;table('every build line once',p=Q)
Q=dict(PAR);Q['rebuild']=1.6;table('build lines 1.6 times',p=Q)
Q=dict(PAR);Q['c']=10;table('C reads 10 min a kit',p=Q)
Q=dict(PAR);Q.update(fix=30,row=.2,line=.7,hline=2.4,test=1);table('hand and tests twice as long',p=Q)
Q=dict(PAR);Q.update(tfix=4,trow=.08);table('trial half as long',p=Q)
table('any lane in any tree',lanetree=False)
table('two trial seats, any tree',lanetree=False,trials=2)
Q=dict(PAR);Q.update(fix=5,row=.05,line=.17,hline=.6,test=.25,tfix=4,trow=.08);table('hand, tests and trials half as long',p=Q)
table('five agents',agents=5)
table('four agents',agents=4)
table('one build at a time (as with one lock)',lanetree=False,oneb=True)
print('## 60 runs with noise');R=[]
for nm,KK,o,al,x in SC:
    for tr in(1,2):
        v=[run(KK,o,alias=al,noise=.35,seed=s,trials=tr,**x)['end'] for s in range(60)];R.append((nm,tr,v));q=sorted(v);print('%-34s trials %d  median %.1f  10-90%% %.1f to %.1f'%(nm,tr,st.median(v),q[6],q[53]))
for tr in(1,2):
    m=[v for n,t,v in R if n=='swarm, this plan' and t==tr][0]
    for n,t,v in R:
        if t==tr and n!='swarm, this plan':d=sorted(a-b for a,b in zip(v,m));print('gain of this plan over',n,tr,'median %.1f  %.1f to %.1f'%(st.median(d),d[6],d[53]))
