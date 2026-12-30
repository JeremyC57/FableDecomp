from plan_mine import *
import statistics as st
# --- checks of the waves
wv={k:i+1 for i,w in enumerate(WV) for k in w};pos={k:i for i,k in enumerate(mine)}
for (a,b),n in P.items():
    A,B=AL.get(a,a),AL.get(b,b)
    if A in pos and B in pos and A!=B and (pos[A]>pos[B] or wv[A]==wv[B]):print('files shared',n,a,wv[A],b,wv[B])
for k in mine:
    for a in KJ[k]['need']:
        if a in pos and pos[a]>pos[k]:print('ORDER BROKEN',a,k)
for a,b in(('WCURE_16','WCURE_3'),('WCURE_16','NHARD_1'),('NSOUND_2','NTEXT_5'),('NSOUND_2','NMIX_21'),('NHEAD_1','WCURE_4'),('NTEXT_2','WSCRIPT_3'),('NCURE_21','WSCRIPT_3'),('NMIX_24','NCURE_7'),('NMIX_1','NMIX_17'),('GETSUBDEF_3','NHARD_17')):
    if pos['C_'+a]>pos['C_'+b]:print('soft link broken',a,b)
import csv as c
hf=collections.defaultdict(set)
for r in c.DictReader(open(O+'/KIT_FILES.tsv'),delimiter='\t'):
    if '/include/' in r['file']:hf[AL.get(r['kit'],r['kit'])].add(r['file'])
for a in mine:
    for b in mine:
        if a<b and hf[a]&hf[b]:print('header in both',a,b,hf[a]&hf[b])
r=run(KJ,mine,alias=AL);print('end',r['end'],{q:round(v/60,1) for q,v in r['busy'].items() if q[-1]!=1})
r2=run(KJ,mine,alias=AL,trials=2)
for nm,kw in(('agents 4',dict(agents=4)),('agents 5',dict(agents=5)),('agents 8',dict(agents=8)),('land 2',dict(lands=2)),('trials2+land2',dict(trials=2,lands=2)),('trials2 agents5',dict(trials=2,agents=5)),('trials 3 land 2 agents 8',dict(trials=3,lands=2,agents=8,m1agents=8))):
    x=run(KJ,mine,alias=AL,**kw);print(nm,'end %.1f M1 %.1f'%(x['end'],x['end1']))
Q=dict(PAR);Q.update(fix=5,row=.05,line=.17,hline=.6,test=.25,tfix=4,trow=.08)
for nm,KK,o,al,x in(('two builders',K,seqo(K),{},dict(mode='two',early=False)),('swarm order file',K,seqo(K),{},dict(early=False)),('plan',KJ,mine,AL,{})):
    y=run(KK,o,alias=al,p=Q,**x);print('hand, tests, trials about half:',nm,'%.1f'%y['end'])
K2={k:dict(v,need=set(v['need'])) for k,v in KJ.items()};K2['C_COMPDELETE_1']['need'].discard('C_GETSUBDEF_3')
print('COMPDELETE free','%.1f'%run(K2,mine,alias=AL)['end'])
sh=lambda L:[k for k in L]
rows=[]
def f(x):return str(int(round(x)))
D=r['done'];out=open('PLAN.tsv','w')
out.write('\t'.join('place wave lane kit joined_with rows header_readers hand_may_start must_land_before_build better_after min_hand min_tests min_trial min_reading_agent min_build min_gate min_landing model_hand_start_h model_landed_h note'.split())+'\n')
SOFT={'C_WCURE_3':'C_WCURE_16','C_NHARD_1':'C_WCURE_16','C_NTEXT_5':'C_NSOUND_2','C_NMIX_21':'C_NSOUND_2','C_WCURE_4':'C_NHEAD_1','C_WSCRIPT_3':'C_NTEXT_2, C_NCURE_21','C_NCURE_7':'C_NMIX_24','C_NHARD_17':'C_GETSUBDEF_3, C_ONEFILE_2 (names)','C_NMIX_24':'C_GETSUBDEF_2 (name)','C_NHEAD_4':'C_NTEXT_10 (name)','C_NCURE_20':'C_ONEFILE_3 (row 00b3c5d0 leaves)'}
NOTE={'C_NSOUND_1':'built 21:29, pre-check done 21:30; reading, then gate','C_GETSUBDEF_1':'second build done 21:29, closing checks were running; 14 kits wait for it','C_GETSUBDEF_3':'opens C_COMPDELETE_1 of lane 2 (by the order)','C_GETSUBDEF_2':'8 rows, no kit before it','C_NENGINE_1':'one kit of three parts; hand work part by part','C_NMIX_1':'26 tests written, none run','C_NCURE_17':'only 27 of 79 rows are its own; start from landed texts','C_NSTL_1':'A decides on 00cd344a','C_NHEAD_4':'last of the fable_string.h / fable_map.h kits here, 27,700 readers','C_NMIX_24':'35 files by hand','C_NTEXT_8':'91 files by hand','C_NHARD_1':'C_NHARD_1 27 rows + C_NHARD_18 19 rows','C_NHARD_3':'text of the 7-row C_BANKFILE_1 (lane 2) first; may go to machine 1','C_NHARD_7':'one header each, no common file','C_NMIX_3':'may go to machine 1','C_NMIX_4':'may go to machine 1','C_NMIX_7':'may go to machine 1','C_NMIX_8':'may go to machine 1','C_WCURE_16':'opens C_NHEAD_1, and C_NHARD_2 of lane 1'}
CQ='test rule for cure rows: ask C first'
i=0
for k in ['C_NSOUND_1','C_GETSUBDEF_1']+mine:
    x=KJ[k];t=r['T'][k];i+=1;d=D[k];b=k in BUILT
    n=NOTE.get(k,'');
    if 'cures' in x['kind']:n=(n+'; ' if n else '')+CQ
    ha=', '.join(sorted({y for q in x['parts'] for y in HANDAFTER.get(q,())}-set(x['parts'])))
    out.write('\t'.join([str(i),'0' if b else str(wv[k]),str(x['lane']),k,' + '.join(x['parts'][1:]) or '-',str(x['n']),str(x['h']),'begun' if b or k in LEFT else 'after '+ha if ha else 'now',', '.join(sorted(x['need'])) or '-',SOFT.get(k,'-')]+(['0']*5 if b else [f(t[q]) for q in('hand','test','trial','read','build')])+[f(t['gate']),f(t['land']),'-' if b else '%.1f'%(d['hand'][0]/60),'%.1f'%(d['land'][1]/60),n or '-'])+'\n')
out.close()
