"""tab.py : table lines of C_ONE_LEFT3 that the builder does not write (not already there): bindings whose only holder is a kit row's HEAD object (stalebind.py), the two lines of 005baf28 and 00c3d090 whose witness says the right name already, and the class table 012d613c of 00d95910"""
import os,subprocess
S=os.environ['S']; KD=S+'/codex_review/kits/C_ONE_LEFT3/'; p=KD+'TABLE_CHANGES.tsv'; T=open(p,encoding='latin1').read(); assert T.endswith('\n'); m=n=0; a_=lambda q:q[1]
out=subprocess.run(['python3',S+'/keep/ED6/stalebind.py','LEFT3','--count'],capture_output=True,text=True,cwd=S+'/lanes/ED2/n1').stdout; open(S+'/lanes/ED2/stalebind_LEFT3.txt','w').write(out); print(out[-900:])
for l in out.splitlines():
    if ' | in HEAD obj' not in l: continue
    x=l.split(' | '); ad,w,old=x[0].split(' ',2); q=x[2].split(); assert x[1]=='in HEAD obj True' and q[:2]==['outside','objects'],l; H=S+'/lanes/ED2/n1/w/h14/on/obj/%s.obj'; assert int(q[2])==len(q[3:]) and not any(old.encode() in open(H%r,'rb').read() for r in q[3:]),l   # the count is over the objects of 4390cc42b0: each of those rows is compiled at this head and must not hold the spelling
    T+='\t'.join(('delete',old,ad,w,'C_ONE_LEFT3: at this head only the object of this row held the spelling'+('; rows that held it in the older object set, compiled at this head: '+' '.join(q[3:]) if q[3:] else '')+'; the address keeps its other line'))+'\n'; m+=1
want={('00477428','0045702e','??0COpinionSet@@QAE@ABV0@@Z'),('005baf28','006cb170','?__uninitialized_copy@std@@YIPAVCCompositeBlendDesc'),('00c3d090','00c33dc0','?SetError@CAudioSystem@@')}
for l in open(S+'/wt_ed2/rebuild/oracles/reloc_bindings.tsv',encoding='latin1'):
    q=l.rstrip('\n').split('\t')
    if len(q)>2 and any(q[1]==a and q[2]==w and q[0].startswith(s) for a,w,s in want):
        r='\t'.join(('delete',q[0],q[1],q[2],'C_ONE_LEFT3: '+('0x00477428 is vector<float>\'s copy constructor; that of COpinionSet calls it and is 0x0067BF90' if a_(q)=='00477428' else 'the object of this row, compiled at this head, has the other name; the address keeps its other line')))+'\n'; n+=1
        if not any(x.startswith('delete\t'+q[0]+'\t'+q[1]+'\t') for x in T.split('\n')): T+=r
assert n==3,n
r='\t'.join(('add','??0COpinionSet@@QAE@ABV0@@Z','0067bf90','0045702e','C_ONE_LEFT3: 19 bytes, `mov eax,[esp+4] / push esi / push eax / mov esi,ecx / call 0x00477428 / ..`, as the copies in 0x00678760 0x0067C2F0 0x0067C330. Fable.exe has this form twice, 0x0067BCA0 and 0x0067BF90, and calls neither; FableWin.pdb has two such names, this one and CArray<float>\'s. INFERRED which is which: VC7.1 writes that of CArray<float> first in our objects of the unit (README, Names)'))+'\n'
if r not in T: T+=r
r='\t'.join(('add','??_7?$CSpawnedFunc1@VCQ_HobbeCaveScript@NScript@@VCScriptThing@@@@6B@','012d613c','00d95910','C_ONE_LEFT3: the constructor stores it at 0x00D95A92, the only reference in .text; slot 0 is 0x00D973A0, slot 4 0x00D97360, all seven slots as in the object'))+'\n'
if r not in T: T+=r
T='\n'.join(dict.fromkeys(T.rstrip('\n').split('\n')))+'\n'   # each line once
open(p,'w',encoding='latin1').write(T); print('table: delete lines added',m,'+',n,'and one class table')
