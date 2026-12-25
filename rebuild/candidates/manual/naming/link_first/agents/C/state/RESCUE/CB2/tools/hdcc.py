# hdcc.py ROW OBJ : compile a landed row as it stands in the tree FABLE_ROOT (catalog flags)
import sys,os,subprocess
W=os.environ['FABLE_ROOT']; os.chdir(W); sys.path[:0]=[os.environ['L']+'/tools',os.environ['LT']+'/naming_batch']; sys.argv=[sys.argv[0],'/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/act8']+sys.argv[1:]
import cmpcopies as C
a,ob=sys.argv[2:4]; src='rebuild/src/compiled/'+C.ent[a]['Source']
r=subprocess.run(['python3','-I',C.CC,W+'/'+src,ob]+C.fl(a),capture_output=True,text=True,cwd=W,timeout=200,env=dict(os.environ,FABLE_REPO=W)); print(r.stdout[-500:],r.stderr[-500:])
