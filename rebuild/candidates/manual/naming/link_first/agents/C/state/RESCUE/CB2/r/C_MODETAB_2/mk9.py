# mk9.py (after C_SIG_1 landed; mkall.sh is history, do not run it again): 008d8620 and its two headers leave, 00741b60 takes the landed comment head
import glob,os,re
S='/tmp/claude-0/s/912842151751/scratchpad/'; R=S+'lanes/CB2/r/C_MODETAB_2/'; H=S+'wt_cb2_h/rebuild/'
for f in glob.glob(R+'e/008d8620*')+glob.glob(R+'et/008d8620*')+[R+'inc/engine/NCreatureMode_CModeDragon%s.h'%x for x in('FireBeam','Hover')]:
    if os.path.exists(f): os.remove(f)
for f in ('all.txt','in.txt','e_rows.txt','all_rows.txt'):
    t=open(R+f).read().split('\n'); open(R+f,'w').write('\n'.join(l for l in t if not l.startswith('008d8620')))
h=open(glob.glob(H+'src/compiled/00/74/*_00741b60.cpp')[0],encoding='latin-1').read().split('\n'); h=h[:next(i for i,l in enumerate(h) if not l.startswith('//'))]
h=[l.replace("CModeDragonHover(CThing* thing)","CModeDragonHover(CThing& thing)").replace("CModeStandBase(CThing*) @","CModeStandBase(CThing&) @") for l in h]
t=open(R+'e/00741b60.cpp',encoding='latin-1').read(); i=t.index('// Class (account C, 2026-12-24)')
open(R+'e/00741b60.cpp','w',encoding='latin-1').write('\n'.join(h)+'\n'+t[i:])
