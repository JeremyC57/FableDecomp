"""objs.py OUTDIR ROW... : compiles the rows' sources as they stand in the worktree to OUTDIR/<row>.obj, with the catalog's flags, through c32x/fx/cc.py. Prints the rows that fail."""
import os,sys,subprocess
W=os.environ['W'];LT=W+'/tools/decomp_pipeline/linux_lane/lane_tools';os.chdir(W);sys.path[:0]=[LT+'/naming_batch',W+'/tools/decomp_pipeline']
import census_pairs as CP
ent=CP.catalog(W);out=sys.argv[1];os.makedirs(out,exist_ok=True)
fl=lambda kv:[f for f in kv.get('CompilerFlags','').split() if f not in('/O2','/Oy','/W3')]
bad=0
for a in sys.argv[2:]:
    kv=ent[a];o=out+'/'+a+'.obj'
    if os.path.exists(o): os.remove(o)
    r=subprocess.run(['timeout','300','nice','-n','10','python3','-I',LT+'/c32x/fx/cc.py','rebuild/src/compiled/'+kv['Source'],o]+fl(kv),capture_output=True,text=True)
    if not os.path.exists(o): bad+=1; print('FAIL',a,(r.stdout+r.stderr)[-400:])
print(len(sys.argv)-2,'rows,',bad,'failed')
