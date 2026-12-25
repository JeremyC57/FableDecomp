"""ccv.py KIT ROW FILE.. : compiles variants FILE with the flags of ROW (tree wt_cb2_h, inc of the kit first); prints size of every .text symbol"""
import sys,os,subprocess
S='/tmp/claude-0/s/912842151751/scratchpad'; G=S+'/wt_cb2_h'; K,a=sys.argv[1:3]; fs=sys.argv[3:]
os.environ.update(W=G,HT=G); sys.argv=[sys.argv[0],S+'/lanes/CB2/r/%s/cmp'%K]; sys.path.insert(0,S+'/lanes/CB2/tools'); sys.dont_write_bytecode=True
import cmpcopies as C
print(C.fl(a)); lead=lambda k: k[2] if isinstance(k[2],str) else (k[2][1] if isinstance(k[2],tuple) else k[2])
for f in fs:
    ob=f[:-4]+'.obj'
    if os.path.exists(ob): os.remove(ob)
    try: r=subprocess.run(['python3','-I',C.CC,f,ob]+C.fl(a)+['-IZ:%s/lanes/CB2/r/%s/inc'%(S,K)]+os.environ.get('X2','').split(),capture_output=True,text=True,cwd=G,env=dict(os.environ,FABLE_ROOT=G,W=G,FABLE_REPO=G),timeout=int(os.environ.get("TO","70")))
    except subprocess.TimeoutExpired: print(os.path.basename(f),'TIMEOUT'); continue
    if not os.path.exists(ob): print(f,'ERR',r.stdout[-600:],r.stderr[-400:]); continue
    print(os.path.basename(f),[(str(lead(k))[:110],v[0],v[2]) for k,v in C.sect(ob).items() if k[1].startswith('.text')])
