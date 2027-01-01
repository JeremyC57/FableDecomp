"""tabL1.py : table lines of C_ONE_LEFT1 that the builder does not write (repeatable): a binding whose only holder is a kit row's HEAD object goes (stalebind.py); the `rewitness` of ?g_pEngineSimulationManager becomes `delete`:
its two other binders (00b80f90 00b80fe0) are thin rows over 00b80ad0, compiled at this head they refer to ?GPSimulationManager@NEngineInternal; the census entry of their unchanged text is from before 00b80ad0 changed"""
import os,subprocess
S=os.environ['S']; KD=S+'/codex_review/kits/C_ONE_LEFT1/'; p=KD+'TABLE_CHANGES.tsv'
T=open(p,encoding='latin1').read(); assert T.endswith('\n'); L=T.split('\n'); n=0; g='?g_pEngineSimulationManager@@3PAVCEngineSimulationManager@@A'
for i,l in enumerate(L):
    q=l.split('\t')
    if q[0]=='rewitness' and q[1]==g: L[i]='\t'.join(('delete',g,q[2],'00b806e0','C_ONE_LEFT1: no landed object has this spelling any more; 00b80f90 and 00b80fe0 include 00b80ad0, which uses ?GPSimulationManager@NEngineInternal')); n+=1
open(p,'w',encoding='latin1').write('\n'.join(L)); T='\n'.join(L)
out=subprocess.run(['python3',S+'/keep/ED6/stalebind.py','LEFT1'],capture_output=True,text=True,cwd=S+'/lanes/ED2/n1').stdout; open(S+'/lanes/ED2/stalebind_LEFT1.txt','w').write(out); m=0
for l in out.splitlines():
    if ' | in HEAD obj' not in l: continue
    x=l.split(' | '); ad,w,old=x[0].split(' ',2)
    if old=='?LookFov@@3MA': continue                 # 0092ae70, outside the kit, still uses it
    assert x[1]=='in HEAD obj True' and x[2].strip()=='outside objects 0',l
    T+='\t'.join(('delete',old,ad,w,'C_ONE_LEFT1: only the HEAD object of this row held the spelling; the address keeps its other line'))+'\n'; m+=1
open(p,'w',encoding='latin1').write(T); print('table: rewitness -> delete',n,'; delete lines added',m)
