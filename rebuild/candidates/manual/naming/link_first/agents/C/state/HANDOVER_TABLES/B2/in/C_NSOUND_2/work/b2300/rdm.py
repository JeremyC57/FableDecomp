"""rdm.py: figures of the logs into the README draft of C_NSOUND_2: error controls (k1.log), tries with the shared headers (hc/go.log), pick-any homes (lists.log)"""
import re
L='SCRATCH/lanes/CD2/'; N=L+'n2/'; t=open(L+'readme_nsound2.md').read(); R=open(N+'rows.txt').read().split(); k=open(N+'k1.log').read(); assert 'K1DONE' in k
e=re.findall(r'(\d+) of (\d+) errors caught; rows (\d+) without a place (\d+)',k); c,n,rw,wo=(sum(int(q[i]) for q in e) for i in range(4)); assert rw==len(R),(rw,len(R))
miss=re.findall(r'^(\w{8}) NOT CAUGHT at \+(\w+) (.*)$',k,re.M); assert n-c==len(miss); eh=[x for x in miss if x[2]=='push -1, constant']; rest=[x for x in miss if x not in eh]
A=lambda r:'0x'+r.upper()
err=f'Of {n} deliberate errors in copies of {rw-wo} of these objects ({wo} rows have no place for one) {c} are caught; {len(eh)} of the other {n-c} change the start value of the exception state, the rest stand in section 3, each with its reason. The errors change displacements of one and of four bytes, constants and conditions; displacements from esp and ebp are left out.'
j=open(N+'lists.log').read(); a=sorted(set(re.findall(r'SELECTION_CHANGE (\w{8}) NODUPLICATES -> ANY',j))); m=re.search(r'(\d+) changed, (\d+) not measured',j); assert int(m[1])==len(a) and m[2]=='0' and {'00c48770','00c48d90'}<=set(a); tm=[x for x in a if x not in('00c48770','00c48d90')]; assert len(tm)==8,tm
j=open(N+'unw.log').read(); u=re.search(r'unwind rows of renamed parents: (\d+)',j)[1]; ALL=re.search(r'unwind rows (\d+) not in MODEL',j)[1]
WHY={'00c44a90':('CAmbientEmitter and its owner','libpk/CAmbientEvent.h'),'00c4b270':('PKCBufferedReader','libpk/PKCBufferedReader.h'),'00c4b300':('PKCBufferedReader, the segment and the source','libpk/PKCBufferedReader.h')}
g=open(N+'hc/go.log').read(); assert 'HCDONE' in g; T='| Row | Class | Shared header | First error of the try |\n|---|---|---|---|\n'
for r,(cl,h) in WHY.items():
    b=re.search(r'== %s\n(.*?)(?=^==|HCDONE)'%r,g,re.S|re.M)[1]; x=re.search(r'error (C\d+: [^\n]*)',b); assert x,(r,b); T+=f'| {A(r)} | {cl} | {h} | {x[1]} |\n'
T+='| 0x00C47F10 | the reply mailboxes, the one-word answers to close and exit | none has them | - |\n| 0x00C11D00 | `CAudioDevice`, the class of the landed 0x00C1C0B0 | none has it | - |'
EV='the state is written again before the first call'
MW={('00c16820','53'):'same result: a text of two-byte characters never leaves an odd number of bytes',('00c169d0','103'):'unreachable: the test before it has already excluded 0',('00c47f10','2f9'):'filler between the last `ret` and the jump table, never run'}
EH5={'00c4b270','00c16050','00c354a0','00c168b0','00c16900','00c16b10','00c48220','00c48290'}
def why(r,o,s):
    if s=='push -1, constant': assert r in EH5,(r,o,s,'reachable: the first call comes before the first state'); return 'unreachable: '+EV
    return MW[r,o]
MT='| Row | Place | Error | Why |\n|---|---|---|---|\n'+'\n'.join(f'| {A(r)} | +0x{o.upper()} | `{s}` | {why(r,o,s)} |' for r,o,s in miss)
LC=len(WHY)+2
for x,y in (('ERRLINE',err),('LOCALTABLE',T),('HDRNEW','3'),('LOCALCOUNT',str(LC)),('UNWINDLINE',f'{u}, and {int(ALL)-int(u)} of parents that keep their name; they run along unedited, but 0x012143C0, 0x012157F0 and 0x01215850 are not in the kit; nor is 0x01211D52, a row of C_NHEAD_3'),
 ('MISSTABLE',MT),('TMPLLIST',', '.join(map(A,tm)))): assert x in t,x; t=t.replace(x,y)
open(L+'readme_nsound2_v.md','w').write(t); print('errors',n,c,'eh',len(eh),'rest',len(rest),'pick-any',len(a))
