"""mkw.py N : $L/kit_C_GETPITEM_N (kit table without a line, MODEL, edits.patch against the head commit, extra/*) from the stage w/WVN. Reads HEAD's texts from git, so a build may stand in the tree"""
import sys; sys.path.insert(0,__file__.rsplit('/',1)[0]); from lib7 import *; import glob,shutil
n=sys.argv[1]; K='C_GETPITEM_'+n; st=L7+'w/WV%s/'%n; D=L7+'kit_%s/'%K; os.makedirs(D+'extra',exist_ok=True); w=lambda p,L: open(p,'w',newline='').write('\n'.join('\t'.join(l) for l in L)+'\n')
R=open(st+'rows').read().split(); J={l.split()[0] for l in open(L7+'w/gw_join')}; ch=set(open(st+'changed').read().split())
w(D+K+'.tsv',[('address','family','kind','side','route','target_spelling','owner_rows','flags')]); open(D+'HAND.tsv','w').close()
w(D+'MODEL.tsv',[('row','edit')]+[(a,'the local CBaseIntelligentPointer / CIntelligentPointer<T> go, engine/CIntelligentPointer.h comes; only unused copies change their name or go; no name of the row changes') for a in R if a not in J])
w(D+'extra/EXPECTED_MOVES.tsv',[('address','from','to')]); w(D+'extra/LEFT.tsv',[('owner','target','X','P','reason'),('00a01b50','00a01b50','?GetPItem@?$CIntelligentPointer@VCThing@@@@.. and ..VCThingAICreature@@@@..','?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ','the two wrong table lines stay until the last kit of the wave (C_GETPITEM_5) deletes them')])
P=[]; miss=[]; tmp=L7+'w/mkw%s/'%n; shutil.rmtree(tmp,ignore_errors=True)
for p in sorted(glob.glob(st+'rebuild/**/*.*',recursive=True)):
    q=p[len(st):]; h=subprocess.run(['git','cat-file','--filters','HEAD:'+q],cwd=W,capture_output=True).stdout; o=tmp+q; os.makedirs(os.path.dirname(o),exist_ok=True); open(o,'wb').write(h)
    r=subprocess.run(['git','diff','--no-index','--binary','--full-index','--',o,p],capture_output=True).stdout
    if r: P.append(r.replace(('a'+o).encode(),('a/'+q).encode()).replace(('b'+p).encode(),('b/'+q).encode()))
    else: miss.append(q)
shutil.rmtree(tmp); open(D+'edits.patch','wb').write(b''.join(P)); print(K,'rows',len(R),'model',len(R)-len(J&set(R)),'patch files',len(P),'without a change',miss,'changed tests',len(ch))
