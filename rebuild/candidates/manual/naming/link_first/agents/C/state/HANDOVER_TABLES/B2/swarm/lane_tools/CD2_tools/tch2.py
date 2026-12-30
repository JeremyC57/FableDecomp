# tch2.py [ROW...]: compile the drafts of C_TCHOMES_1 against the draft headers; pk_all's first line and the wrong or reached copies
import os,subprocess,sys
I=os.environ['L']+'/in/C_TCHOMES_1/'; T=os.environ['L']+'/nv/tch/'; K=sys.argv[1:] or sorted(x[:8] for x in os.listdir(I+'src'))
for r in K:
    o=T+r+'.obj'
    if os.path.exists(o): os.remove(o)
    x=subprocess.run(['python3','-I',os.environ['LT']+'/c32x/fx/cc.py',I+'src/'+r+'.cpp',o],capture_output=True,text=True,env={**os.environ,'FABLE_HDR_OVERLAY':I+'ov'})
    if not os.path.exists(o): print('==',r,x.stdout[-900:]); continue
    y=subprocess.run(['python3','-I','-B',os.environ['LT']+'/pk_all/pk_all.py',o,r,'--leaf=x','--tsv','--nohome=rebuild/oracles/nohome_copies.tsv','--reach-vtables'],capture_output=True,text=True).stdout.splitlines(); print(r,y[0][:200],[l.split('\t')[-1][:60] for l in y if l.startswith('NEQ') or '\ty\t' in l],flush=True)
