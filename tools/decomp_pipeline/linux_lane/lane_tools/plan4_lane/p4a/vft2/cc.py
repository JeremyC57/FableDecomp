# cc.py ADDR SRC OBJ : compile SRC with ADDR's catalog flags (run from the worktree root)
import os,sys,subprocess
LT='tools/decomp_pipeline/linux_lane/lane_tools'
sys.path.insert(0,LT+'/naming_batch'); import census_pairs as CP
ent=CP.catalog('.'); kv=ent[sys.argv[1]]
fl=[f for f in kv.get('CompilerFlags','').split() if f not in ('/O2','/Oy','/W3')]
r=subprocess.run([sys.executable,'-I',LT+'/c32x/fx/cc.py',sys.argv[2],sys.argv[3]]+fl,capture_output=True,text=True)
print(kv.get('CompilerFlags',''), 'rc',r.returncode); sys.stdout.write(r.stdout[-3000:]+r.stderr[-3000:])
