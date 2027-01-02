"""home_report.py KITDIR : home_change.py --report over the rows of the kit, HEAD object against new object (both directions: strong to pick-any and pick-any to strong)"""
import os,sys,glob,subprocess; W=os.environ['W'].rstrip('/')+'/'; K=os.environ['K'].rstrip('/')+'/'; o=K+'o/'
KD=sys.argv[1]   # before mkt, which sets sys.argv
import mk; from lib7 import flags; HD={l.split('\t')[0]:l.split('\t')[1] for l in open(K+'HAND.tsv') if l.split('\t')[0]==l.rstrip('\n').split('\t')[3]}
NM={a:(HD.get(a,n),n) for a,n in mk.LEAF.items()}
if subprocess.run(['git','status','--porcelain','--','rebuild'],cwd=W,capture_output=True,text=True).stdout.strip(): sys.exit('the tree is not clean: the objects of the head cannot be compiled')
for a in NM:   # the objects of the head
    f=W+'rebuild/src/compiled/'+mk.info(a)[0]; subprocess.run(['python3','-I','-B',W+'tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',f,o+'h_%s.obj'%a,*flags(a)],cwd=W,env=dict(os.environ,FABLE_ROOT=W[:-1],FABLE_REPO=W[:-1]),capture_output=True)
open(o+'measure.tsv','w').write(''.join('%s\t%s\t%s\t%s\t%s\n'%(a,o+'h_%s.obj'%a,o+mk.PAR.get(a,a)+'.obj',h,n) for a,(h,n) in NM.items()))
r=subprocess.run(['python3',W+'tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/home_change.py','--report',KD,o+'measure.tsv'],capture_output=True,text=True); print((r.stdout+r.stderr).strip()); print('rc',r.returncode,'rows',len(NM))
