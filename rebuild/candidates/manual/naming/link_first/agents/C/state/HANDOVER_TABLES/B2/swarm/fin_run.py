import sys,statistics as st
import fin_sim as F
from fin_sim import *
import plan_mine as M
J=[(('C_NENGINE_1','C_NENGINE_2','C_NENGINE_3'),15),(('C_NHARD_6','C_NHARD_10'),0),(('C_NHARD_7','C_NHARD_12'),0),(('C_NHARD_1','C_NHARD_18'),0),(('C_NHARD_3','C_NHARD_19'),0)]
K.pop('C_BANKFILE_1',None);F.HANDAFTER.pop('C_NHARD_3',None);K['C_NHARD_3']['need']=set();K['C_NHARD_3']['h']=0;K['C_COMPDELETE_1']['need'].discard('C_GETSUBDEF_3')
KJ,AL=join(K,J);mine=M.mine;wc=M.wc
SC=[('order file',K,seqo(K),{},dict(early=False)),('order+joins',KJ,seqo(KJ),AL,dict(early=False)),('C waves',KJ,wc,AL,{}),('plan',KJ,mine,AL,{})]
WF=['GETSUBDEF_3 GETSUBDEF_2 NMIX_1 WCURE_16 NTEXT_8 NSOUND_2','NSOUND_3 WSCRIPT_1 NSTL_1 NHEAD_3 WSCRIPT_2 NMIX_17','NENGINE_1 NTEXT_2 NCURE_6 NTEXT_1 NTEXT_7 NMIX_11',
'NSOUND_4 NHEAD_1 NHEAD_4 WSCRIPT_5 NCURE_20 NMIX_14','NMIX_24 NCURE_21 NCURE_17 WSCRIPT_4 NTEXT_6 NMIX_18','NTEXT_3 NCURE_7 NMIX_13 WSCRIPT_3 NHARD_6 NTEXT_4','NTEXT_5 NCURE_1 NCURE_11 NMIX_22 NMIX_21 NHARD_7',
'WCURE_3 WCURE_4 NCURE_12 NHARD_1 NHARD_17','NMIX_3 NMIX_4 NHARD_3 NMIX_7 NMIX_8']
WF=[['C_'+x for x in w.split()] for w in WF]
fin=[x for w in WF for x in w];assert sorted(fin)==sorted(mine),set(fin)^set(mine)
KF={k:dict(v) for k,v in KJ.items()};KF['C_GETSUBDEF_2']['lane']=3
SC.append(('final',KF,fin,AL,{}))
two=('two builders',K,seqo(K),{},dict(mode='two',early=False))
def line(tag,p,**kw):
    o=[]
    for nm,KK,q,al,x in [two]+SC:
        a=dict(kw);a.update(x);r=run(KK,q,alias=al,p=p,**a);o.append('%s %.1f'%(nm,r['end']))
    b=r['busy'];print('%-34s'%tag,' | '.join(o),' last: C %.1f land %.1f trial %.1f heavy %.1f ag %.1f'%(b['C',]/60,b['land',]/60,b['tr',2]/60,b['hv',2]/60,b['ag',2]/60))
if __name__!='__main__':line=lambda *a,**k:None
B=dict(PAR)
F.START=None;line('old model',B)
F.START=(52,4);line('+start state',B)
B['lag']=5;B['tree4']=4;line('+lag 5, 6b of lane 4 in wt_cd2',B)
D=dict(B);D['c']=8;line('+C 8 min',D)
E=dict(D);E['ts']=.3;line('+30% of tests on trial place',E)
line('same, two trial places',E,trials=2)
X=dict(E);X['ts']=.5;X['hs']=.2;line('50% tests 20% hand on trial',X)
line('same, two trial places',X,trials=2)
X=dict(E);X['c']=5;line('central but C 5',X)
X=dict(E);X['c']=10;line('central but C 10',X)
X=dict(E);X['c']=10;line('C 10, two trial places',X,trials=2)
X=dict(E);X['strict']=0;line('central, cure tests waived',X)
X=dict(E);X['strict']=0;line('waived, two trial places',X,trials=2)
line('four agents',E,agents=4)
line('two trial places, 1 build',E,trials=2,oneb=True,lanetree=False)
X=dict(E);X['rebuild']=1.6;line('build lines 1.6 times',X)
X=dict(E);X.update(fix=30,row=.2,line=.7,hline=2.4,test=1);line('hand and tests twice as long',X)
X=dict(E);X.update(fix=5,row=.05,line=.17,hline=.6,test=.25,tfix=4,trow=.08);line('hand, tests, trials half',X)
line('landing twice as fast',E,lands=2)
R={}
if __name__!='__main__':SCN=[]
else:SCN=[two]+SC
for nm,KK,q,al,x in SCN:
    for tr in(1,2):
        R[nm,tr]=[run(KK,q,alias=al,p=E,noise=.35,seed=s,trials=tr,**x)['end'] for s in range(60)]
        v=sorted(R[nm,tr]);print('noise %-12s trials %d median %.1f 10-90 %.1f to %.1f'%(nm,tr,st.median(v),v[6],v[53]))
for tr in((1,2) if R else ()):
    for nm in('order file','order+joins','C waves','plan'):
        for ref in ('final',):
            if (ref,tr) in R:
                d=sorted(a-b for a,b in zip(R[nm,tr],R[ref,tr]));print(ref,'against',nm,'trials',tr,'gain median %.1f, %.1f to %.1f'%(st.median(d),d[6],d[53]))
