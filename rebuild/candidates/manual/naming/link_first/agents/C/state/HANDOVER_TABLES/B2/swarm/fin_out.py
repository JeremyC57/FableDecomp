import csv,io,contextlib
with contextlib.redirect_stdout(io.StringIO()):
    import fin_run as R
from fin_run import *
r=run(KF,fin,alias=AL,p=E);D=r['done'];f=lambda x:str(int(round(x)))
old={x['kit']:x for x in csv.DictReader(open('PLAN.tsv'),delimiter='\t')}
wv={k:i+1 for i,w in enumerate(WF) for k in w}
N={'C_GETSUBDEF_1':'pre-check passed 21:39 (pb.log); closing checks, new sha to C, gate; 14 kits wait',
'C_NSOUND_1':'NOT built: pre-check stopped 21:30:33 (Leaf line of 01224b20), whole line runs again since 21:32:36, sha about 22:30 (estimate); 201 rows and 12 thin',
'C_GETSUBDEF_3':'better tests, trial checks again, README; its landing frees 4 kits here',
'C_GETSUBDEF_2':'drafts stand in lanes/CB3: build in wt_cb3 (lane 3 tools), wt_cd2 is taken; waits for no kit (8 rows, no shared file with C_GETSUBDEF_1)',
'C_NMIX_1':'26 tests written, none run; look at the Leaf lines before the build; first free build in wt_cb3 after C_GETSUBDEF_2',
'C_WCURE_16':'header CPersonalScript_EmptyScript.h is not off by default: diff to the coordinator and C first; opens C_NHEAD_1, and C_NHARD_2 of lane 1',
'C_NTEXT_8':'91 files by hand; first kit for wt_cd2 while the sound chain waits',
'C_NSOUND_2':'its 6b trial (kitchk.sh) needs wt_cd2 and build.lock: only after the build of C_NSOUND_1',
'C_NSOUND_3':'seven headers to the coordinator first; tests, README',
'C_NSTL_1':'00cd344a: proof into the README, A decides',
'C_NHEAD_3':'starts from the CSalPlatform.h of C_NMIX_1',
'C_NMIX_17':'drop the 15 files that C_NMIX_1 holds now (00c55270 and thin rows)',
'C_NENGINE_1':'one kit of three parts, one agent; first build when all parts are clean; header text on the landed C_GETSUBDEF_1',
'C_NCURE_6':'drop 005c3180 (now in C_GETSUBDEF_3)','C_NCURE_7':'drop 006b1a20 006b1d30 007f53b0 (now in C_GETSUBDEF_3)',
'C_NHEAD_4':'fable_string.h, fable_map.h: 27,699 readers, header to the coordinator first, no other gate beside it',
'C_NHEAD_1':'7,762 readers; two headers not off by default: to the coordinator first',
'C_NCURE_20':'drop 00b3c5d0 (goes with C_ONEFILE_3)','C_NCURE_17':'27 of 79 rows are its own; start from landed texts',
'C_NMIX_24':'35 files by hand','C_NHARD_1':'C_NHARD_1 27 rows + C_NHARD_18 19 rows; 00d408b0 goes to BACK.tsv',
'C_NHARD_7':'one header each, both to the coordinator first','C_NHARD_3':'waits for nothing: C_BANKFILE_1 landed 27 December and the prepared CBankFile.h equals HEAD; may go to machine 1',
'C_NSOUND_4':'10 headers','C_NHARD_6':'same container and sort family'}
for k in('C_NMIX_3','C_NMIX_4','C_NMIX_7','C_NMIX_8'):N[k]='may go to machine 1'
S=dict((k,v['better_after']) for k,v in old.items());S['C_NHARD_3']='-'
out=open('PLAN_FINAL.tsv','w');h=open('PLAN.tsv').readline();out.write(h);H=h.rstrip('\n').split('\t')
for i,k in enumerate(['C_GETSUBDEF_1','C_NSOUND_1']+fin):
    x=KF[k];t=dict(r['T'][k]);b=k in BUILT;o=times(k,x,E)
    te=E['test']*x['t'] if k not in LEFT and not b else 0
    cure='cures' in x['kind'];n=N.get(k,'')
    if cure:n=(n+'; ' if n else '')+'nameonly.py first: every row that is not name-only needs its own test'
    v=[i+1,0 if b else wv[k],old[k]['lane'],k,' + '.join(x['parts'][1:]) or '-',x['n'],x['h'],'begun' if b or k in LEFT else 'now',', '.join(sorted(x['need'])) or '-',S[k]]
    v+=(['0']*4+([f(52) if k=='C_NSOUND_1' else '4']) if b else [f(o['hand']),f(te),f(o['trial']-E['ts']*te),f(o['read']),f(o['build'])])+[f(o['gate']),f(o['land']),'-' if b else '%.1f'%(D[k]['hand'][0]/60),'%.1f'%(D[k]['land'][1]/60),n or '-']
    assert len(v)==len(H);out.write('\t'.join(map(str,v))+'\n')
out.close()
for i,w in enumerate(WF):print(i+1,', '.join(' + '.join([k]+[p[p.rfind('_'):] for p in KF[k]['parts'][1:]]) for k in w),'| %.1f | %.1f to %.1f'%(min(D[k]['hand'][0] for k in w)/60,min(D[k]['land'][1] for k in w)/60,max(D[k]['land'][1] for k in w)/60))
print('end',r['end'],r['end1'],{q:round(v/60,1) for q,v in r['busy'].items()})
L=sorted(D[k]['land'][1]/60 for k in KF);print(len(L),'landings; max in 12 h',max(sum(1 for y in L if x<=y<x+12) for x in L))
for k in('C_ONEFILE_2','C_STRPARSER_1','C_COMPDELETE_1'):print(k,round(D[k]['land'][1]/60,1))
