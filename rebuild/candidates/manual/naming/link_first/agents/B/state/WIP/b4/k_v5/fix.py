import shutil,os
K=os.environ['S']+'/p9_b4/k_v5/'
for f in ('CATALOG_EDITS.tsv','MANIFEST_RELABEL.tsv','DIFFCOPY_OK.txt','DIFFCOPY_REF.tsv'):
    if os.path.exists(K+f): shutil.copy(K+f,OUT+'/'+f)
assert 'build_candidates' not in open(OUT+'/FILES.tsv').read()
# the binding of the row's own string class: used by 0x00527BB0 alone (git grep of src, tests, include, reloc_bindings), so it goes with the class
X='??0CCharString@FableCopy_00527bb0@@QAE@ABU01@@Z'; p=OUT+'/TABLE_CHANGES.tsv'; t=open(p).read(); assert X not in t
open(p,'w').write(t.rstrip('\n')+'\ndelete\t%s\t0099ec30\t00527bb0\trespell_batch B_VECGROW_1: every binder of this spelling is respelt (00527bb0)\n'%X)
p=OUT+'/RESIDUAL_OK.tsv'; t=open(p).read() if os.path.exists(p) else 'symbol\treason\n'
open(p,'w').write(t.rstrip('\n')+'\n%s\tthe text census greps the class and member names, which also match 007ae1d0; no landed source, test or header holds FableCopy_00527bb0 outside 00527bb0, and its only binding is that row\'s\n'%X)
Y='?__uninitialized_copy@std@@YIPAUSNamedRecord0C@FableCopy_00527bb0@@PBU23@0PAU23@ABU__false_type@@@Z'; t=open(p).read(); assert Y not in t
open(p,'w').write(t.rstrip('\n')+'\n%s\tthe text census greps `std::__uninitialized_copy`, which other instances share; the namespace FableCopy_00527bb0 of this symbol is in no landed source, test or header but 00527bb0\n'%Y)
