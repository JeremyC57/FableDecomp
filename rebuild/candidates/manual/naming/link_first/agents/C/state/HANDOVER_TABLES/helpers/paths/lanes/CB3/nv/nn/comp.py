# comp.py ROWS OUTDIR: compiles the landed source of each row of tree W with its catalog flags, one at a time; failures to OUTDIR/failed.txt
import os,sys,subprocess
LT=os.environ['LT']; os.chdir(os.environ['W']); sys.path.insert(0,LT+'/naming_batch'); import census_pairs as CP
ent=CP.catalog('.'); rf,O=sys.argv[1:3]; os.makedirs(O,exist_ok=True)
for a in open(rf).read().split():
    o=f'{O}/{a}.obj'
    if os.path.exists(o): continue
    if a not in ent: open(O+'/failed.txt','a').write(a+' not in the catalog\n'); continue
    try: subprocess.run(['nice','-n','15','timeout','90','python3','-I',LT+'/c32x/fx/cc.py','rebuild/src/compiled/'+ent[a]['Source'],o]+[f for f in (ent[a].get('CompilerFlags') or '').split() if f not in('none','(none)')],capture_output=True)
    except Exception as e: pass
    if not os.path.exists(o): open(O+'/failed.txt','a').write(a+' no object\n')
print('done')
