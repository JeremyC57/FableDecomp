"""cchead.py KIT ROW.. : compiles the HEAD text of each row into r/KIT/cmp/ROW.head.obj (for copychk.sh); same setup as try1.py, nothing else is written"""
import sys,os
S='/tmp/claude-0/s/912842151751/scratchpad'; G=S+'/wt_cb2_g'; K=sys.argv[1]; rows=sys.argv[2:]; R=f'{S}/lanes/CB2/r/{K}'; os.makedirs(R+'/cmp',exist_ok=True)
os.environ.update(W=G,HT=G); sys.argv=[sys.argv[0],R+'/cmp']; sys.path.insert(0,S+'/lanes/CB2/tools'); sys.dont_write_bytecode=True
import cmpcopies as C
for a in rows:
    try: print(a,C.cc(a,'head')[-40:])
    except Exception as e: print(a,'FAILED',str(e)[:200])
