"""rdm.py: figures of the logs into the README draft of C_NSOUND_2: error controls (k1.log), tries with the shared headers (hc/go.log), pick-any homes (lists.log)"""
import re
L='SCRATCH/lanes/CD2/'; N=L+'n2/'; t=open(L+'readme_nsound2.md').read(); R=open(N+'rows.txt').read().split(); k=open(N+'k1.log').read(); assert 'K1DONE' in k
e=re.findall(r'(\d+) of (\d+) errors caught; rows (\d+) without a place (\d+)',k); c,n,rw,wo=(sum(int(q[i]) for q in e) for i in range(4)); assert rw==len(R),(rw,len(R))
miss=re.findall(r'^(\w{8}) NOT CAUGHT at \+(\w+) (.*)$',k,re.M); assert n-c==len(miss); eh=[x for x in miss if x[2]=='push -1, constant']; rest=[x for x in miss if x not in eh]
A=lambda r:'0x'+r.upper()
err=f'Of {n} deliberate errors in copies of {rw-wo} of these objects ({wo} rows have no place for one) {c} are caught; {len(eh)} of the other {n-c} change the start value of the exception state, the rest stand in section 3.'
j=open(N+'lists.log').read(); a=sorted(set(re.findall(r'SELECTION_CHANGE (\w{8}) NODUPLICATES -> ANY',j))); m=re.search(r'(\d+) changed, (\d+) not measured',j); assert int(m[1])==len(a) and m[2]=='0' and {'00c48770','00c48d90'}<=set(a); tm=[x for x in a if x not in('00c48770','00c48d90')]; assert len(tm)==8,tm
u=re.search(r'unwind rows of renamed parents: (\d+)',j)[1]; ALL=re.search(r'unwind rows (\d+) not in MODEL',j)[1]
WHY={'00c2d260':('CInstanceManager, CInstance, SThemeRequest','libpk/CInstanceManager.h'),'00c2d420':('CInstanceManager, CInstance, SThemeRequest','libpk/CInstanceManager.h'),'00c2d520':('CInstanceManager, CInstance, SThemeRequest','libpk/CInstanceManager.h'),'00c2d5e0':('CInstanceManager, CInstance, CInterpolatedFloat, SThemeRequest','libpk/CInstanceManager.h'),
 '00c38510':('CSoundAtmosChannel','libpk/CSoundAtmos.h'),'00c38830':('CInstance','libpk/CInstance.h'),'00c38840':('CInstance','libpk/CInstance.h'),'00c38a20':('CInstance','libpk/CInstance.h'),'00c38cd0':('CInstance, CInterpolatedFloat','libpk/CInstance.h'),'00c3a8f0':('CInterpolatedFloat','libpk/CInstance.h'),'00c46f40':('CAmbientSource, CSoundAtmosChannel','libpk/CAmbientSource.h, libpk/CSoundAtmos.h')}
g=open(N+'hc/go.log').read(); assert 'HCDONE' in g; T='| Row | Class | Shared header | First error of the try |\n|---|---|---|---|\n'
for r,(cl,h) in WHY.items():
    b=re.search(r'== %s\n(.*?)(?=^==|HCDONE)'%r,g,re.S|re.M)[1]; x=re.search(r'error (C\d+: [^\n]*)',b); assert x,(r,b); T+=f'| {A(r)} | {cl} | {h} | {x[1]} |\n'
T+='| 0x00C47F10 | the reply mailboxes and replies, `C16BitSamplePtr`, `CPKDecompressedStream` | none has them | - |\n| 0x00C48640 | the thread and its parameters, named after 0x00C355E0 | none has them | - |\n| 0x00C48290 | `PKCThreadManager` | none has it | - |\n| 0x00C44A90 | `CAmbientEmitter` and its owner, `CSoundAtmosChannel` | not tried: a caller, only the name in it changes | - |\n| 0x00C168B0 | the class of its constructor, named by address | none has it | - |'
for x,y in (('ERRLINE',err),('LOCALTABLE',T),('HDRNEW','1'),('UNWINDLINE',f'{u}, and {int(ALL)-int(u)} of parents that keep their name; all join the kit unedited'),
 ('MISSLIST','; '.join(f'{A(r)} +0x{o.upper()} `{s}`' for r,o,s in rest)),('EHLIST',', '.join(sorted({A(x[0]) for x in eh}))),('TMPLLIST',', '.join(map(A,tm)))): assert x in t,x; t=t.replace(x,y)
open(L+'readme_nsound2_v.md','w').write(t); print('errors',n,c,'eh',len(eh),'rest',len(rest),'pick-any',len(a))
