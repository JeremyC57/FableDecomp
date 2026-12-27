"""addjoin.py KIT ADDR.. : landed thin rows that join a kit with their HEAD text (no change of their own): text into r/KIT/e, address into r/KIT/in.txt"""
import sys,glob,shutil
S='/tmp/claude-0/s/912842151751/scratchpad/'; R=S+'lanes/CB2/r/%s/'%sys.argv[1]; t=open(R+'in.txt').read().split()
for a in sys.argv[2:]:
    f=glob.glob(S+'wt_cb2_h/rebuild/src/compiled/%s/%s/*_%s.cpp'%(a[:2],a[2:4],a)); assert len(f)==1 and a not in t; shutil.copy(f[0],R+'e/%s.cpp'%a); t.append(a)
open(R+'in.txt','w').write('\n'.join(sorted(t))+'\n'); print(sys.argv[1],len(t),'rows')
