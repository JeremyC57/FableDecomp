import os, sys, time, subprocess
ROOT=os.getcwd(); LT=ROOT+'/tools/decomp_pipeline/linux_lane/lane_tools'
sys.path.insert(0, LT+'/naming_batch'); import census_pairs as CP
ent=CP.catalog(ROOT); out=sys.argv[1]
for a in sys.argv[2:]:
    kv=ent[a]; fl=[f for f in kv.get('CompilerFlags','').split() if f not in ('/O2','/Oy','/W3')]
    t=time.time(); r=subprocess.run(['python3','-I',LT+'/c32x/fx/cc.py','rebuild/src/compiled/'+kv['Source'],out+'/'+a+'.obj']+fl,capture_output=True,text=True)
    print(a, '%.1fs'%(time.time()-t), r.returncode, os.path.getsize(out+'/'+a+'.obj') if os.path.exists(out+'/'+a+'.obj') else 0, kv['Source'])
