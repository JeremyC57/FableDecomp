"""check20.py SEED N: random uses from tmp/edits.tsv; per use the retail instruction (objdump on Fable.exe itself, not our tools' byte reader) at the place where the
landed object has the used name, and the address it goes to, beside the home of the name that will stand."""
import sys,os,random,subprocess,re
sys.dont_write_bytecode=True; H=os.path.dirname(os.path.abspath(__file__)); sys.path[:0]=[H]
from work import *
E=[l.rstrip('\n').split('\t') for l in open(T+'/tmp/edits.tsv')][1:]; HM={(r[0]):r[2] for r in RD('decide.tsv')[1:] if r[1]=='use'}
U=[r for r in E if r[2]=='use']; random.seed(int(sys.argv[1])); random.shuffle(U); k=0; ok=0
exe=S+'/dl/game/Fable The Lost Chapters/Fable.exe'
for a,i,d,x,n in U:
    if k==int(sys.argv[2]): break
    o0,_=head(a)
    if not o0: continue
    va=int(a,16); f=funcs(o0); me=[(nm,q) for nm,q in f.items() if not vs_retail(q,va,X_)[0] and any(s==x for _,_,s,_ in q[1])]
    if not me: continue
    off=[o for o,_,s,_ in me[0][1][1] if s==x][0]; r=subprocess.run(['objdump','-d','-M','intel','--no-show-raw-insn','--start-address=%d'%(va+off-12),'--stop-address=%d'%(va+off+4),exe],capture_output=True,text=True).stdout
    # resync: disassemble from the function start
    r=subprocess.run(['objdump','-d','-M','intel','--no-show-raw-insn','--start-address=%d'%va,'--stop-address=%d'%(va+off+4),exe],capture_output=True,text=True).stdout.strip().split('\n')[-1]
    h=HM[i] if len(sys.argv)<4 else sys.argv[3]; m=re.search(r'0x([0-9a-f]+)|\b([0-9a-f]{6})\b\s*$',r.split('\t')[-1]); t=(m[1] or m[2]) if m else '?'; g=int(t,16)==int(h,16) if m else False
    k+=1; ok+=g; print(k,a,'entry',i,'|',r.strip().replace('\t',' '),'| home',h,'| HOLDS' if g else '| DIFFERS','|',x[:60],'=>',n[:70])
print(ok,'of',k,'hold')
