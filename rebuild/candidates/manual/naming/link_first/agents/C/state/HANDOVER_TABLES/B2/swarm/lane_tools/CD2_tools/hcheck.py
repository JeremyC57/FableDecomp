# hcheck.py KIT: gate step 5's own judge (kit/harmless_copy.py check) on every line of the kit's DIFFCOPY_REF.tsv, on the built objects, before the gate
import os,sys,subprocess; L,W,LT,KITS=(os.environ[x] for x in('L','W','LT','KITS')); K=sys.argv[1]; D=f'{KITS}/{K}'; O=f'{L}/b/{K}/_work/obj/'; os.chdir(W); sys.path[:0]=[LT+'/naming_batch']; import census_pairs as CP; ent=CP.catalog('.'); bad=n=0
leaf={l.split('\t')[0]:l.split('\t')[1] for l in open(D+'/OWNERS.tsv').read().splitlines()[1:]}
for l in open(D+'/DIFFCOPY_REF.tsv').read().splitlines()[1:]:
    h,a,s=l.split('\t')[:3]; ho=f'{L}/nv/ref_{h}.obj'
    if not os.path.exists(ho): subprocess.run(['python3','-I',LT+'/c32x/fx/cc.py','rebuild/src/compiled/'+ent[h]['Source'],ho]+(ent[h].get('CompilerFlags') or '').split(),capture_output=True)
    t=f'{L}/nv/pk_{a}.tsv'; open(t,'w').write(subprocess.run(['python3','-I','-B',LT+'/pk_all/pk_all.py',O+a+'.new.obj',a,'--leaf='+leaf[a],'--tsv'],capture_output=True,text=True).stdout)
    r=subprocess.run(['python3','-B',LT+'/coordinator/kit/harmless_copy.py','check',D,a,h,s,O+a+'.new.obj',t,ho],capture_output=True,text=True); n+=1; bad+=r.returncode!=0; os.remove(t)
    if r.returncode: print((r.stdout+r.stderr).strip()[-300:])
print('HCHECK',K,n,'copies,',bad,'refused')
