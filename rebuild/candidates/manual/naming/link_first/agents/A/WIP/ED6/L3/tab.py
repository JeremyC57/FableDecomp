"""tab.py : table lines of C_ONE_LEFT3 that the builder does not write (repeatable): bindings whose only holder is a kit row's HEAD object (stalebind.py), the two lines of 005baf28 and 00c3d090 whose witness says the right name already, and the class table 012d613c of 00d95910"""
import os,subprocess
S=os.environ['S']; KD=S+'/codex_review/kits/C_ONE_LEFT3/'; p=KD+'TABLE_CHANGES.tsv'; T=open(p,encoding='latin1').read(); assert T.endswith('\n'); m=n=0
out=subprocess.run(['python3',S+'/keep/ED6/stalebind.py','LEFT3','--count'],capture_output=True,text=True,cwd=S+'/lanes/ED2/n1').stdout; open(S+'/lanes/ED2/stalebind_LEFT3.txt','w').write(out); print(out[-900:])
for l in out.splitlines():
    if ' | in HEAD obj' not in l: continue
    x=l.split(' | '); ad,w,old=x[0].split(' ',2); assert x[1]=='in HEAD obj True' and x[2].strip()=='outside objects 0',l
    T+='\t'.join(('delete',old,ad,w,'C_ONE_LEFT3: only the HEAD object of this row held the spelling; the address keeps its other line'))+'\n'; m+=1
want={('005baf28','006cb170','?__uninitialized_copy@std@@YIPAVCCompositeBlendDesc'),('00c3d090','00c33dc0','?SetError@CAudioSystem@@')}
for l in open(S+'/wt_ed2/rebuild/oracles/reloc_bindings.tsv',encoding='latin1'):
    q=l.rstrip('\n').split('\t')
    if len(q)>2 and any(q[1]==a and q[2]==w and q[0].startswith(s) for a,w,s in want):
        r='\t'.join(('delete',q[0],q[1],q[2],'C_ONE_LEFT3: the object of this row, compiled at this head, has the other name; the address keeps its other line'))+'\n'; n+=1
        if not any(x.startswith('delete\t'+q[0]+'\t'+q[1]+'\t') for x in T.split('\n')): T+=r
assert n==2,n
r='\t'.join(('add','??_7?$CSpawnedFunc1@VCQ_HobbeCaveScript@NScript@@VCScriptThing@@@@6B@','012d613c','00d95910','C_ONE_LEFT3: the constructor stores it at 0x00D95A92, the only reference in .text; slot 0 is 0x00D973A0, slot 4 0x00D97360, all seven slots as in the object'))+'\n'
if r not in T: T+=r
open(p,'w',encoding='latin1').write(T); print('table: delete lines added',m,'+',n,'and one class table')
