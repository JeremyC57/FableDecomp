"""tab.py : table lines of C_ONE_LEFT2 that the builder does not write (repeatable): bindings whose only holder is a kit row's HEAD object (stalebind.py), and the four lines of 00440c40 004507a1 0049c770 that no landed object holds any more"""
import os,subprocess
S=os.environ['S']; KD=S+'/codex_review/kits/C_ONE_LEFT2/'; p=KD+'TABLE_CHANGES.tsv'; T=open(p,encoding='latin1').read(); assert T.endswith('\n'); m=n=0
out=subprocess.run(['python3',S+'/keep/ED6/stalebind.py','LEFT2'],capture_output=True,text=True,cwd=S+'/lanes/ED2/n1').stdout; open(S+'/lanes/ED2/stalebind_LEFT2.txt','w').write(out)
for l in out.splitlines():
    if ' | in HEAD obj' not in l: continue
    x=l.split(' | '); ad,w,old=x[0].split(' ',2); assert x[1]=='in HEAD obj True' and x[2].strip()=='outside objects 0',l
    T+='\t'.join(('delete',old,ad,w,'C_ONE_LEFT2: only the HEAD object of this row held the spelling; the address keeps its other line'))+'\n'; m+=1
want={('00440c40','007b80b0','??1CPrimitiveHandleVector@@'),('004507a1','00ada240','?_M_erase@CGroupToIndexMap@@'),('004507a1','00adcb90','?_M_erase@?$_Rb_tree@KU?$pair@$$CBKJ@std@@U?$less@K@2@@std@@'),('0049c770','008e8ac0','?PeekAllThings@CThingSearchTools@@')}
for l in open(S+'/wt_ed2/rebuild/oracles/reloc_bindings.tsv',encoding='latin1'):
    q=l.rstrip('\n').split('\t')
    if len(q)>2 and any(q[1]==a and q[2]==w and q[0].startswith(s) for a,w,s in want):
        r='\t'.join(('delete',q[0],q[1],q[2],'C_ONE_LEFT2: no landed object holds this spelling any more; the address keeps its other line'))+'\n'; n+=1
        if r not in T: T+=r
assert n==4,n; open(p,'w',encoding='latin1').write(T); print('table: delete lines added',m,'+',n)
