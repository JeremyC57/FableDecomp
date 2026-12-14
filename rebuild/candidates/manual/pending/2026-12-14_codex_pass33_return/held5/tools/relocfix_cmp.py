# relocfix_cmp.py <root> <objdir> <new reloc_identity.py> [payload.json ...] : for every row of the payloads that has an object under <objdir>, run
# function_relocs (the relocation reader of the landing verifier) from the repo's reloc_identity.py and from the patched copy, same arguments,
# and report rows whose result differs. Also prints, for differing rows, the function each reader chose.
import sys,os,json,importlib.util,re
root,objdir,newpy=sys.argv[1:4]; os.environ['FABLE_ROOT']=root
sys.path.insert(0,'/home/user/FableDecomp/tools/decomp_pipeline'); sys.dont_write_bytecode=True
import verify_and_land as V, reloc_identity as OLD
spec=importlib.util.spec_from_file_location('reloc_identity_new',newpy); NEW=importlib.util.module_from_spec(spec); spec.loader.exec_module(NEW)
cat={}
for l in open(root+'/rebuild/oracles/auto-re-candidates.tsv').read().splitlines()[1:]:
    q=l.split('\t'); cat[q[0]]=int(q[2])
n=same=0; diff=[]; miss=0
for pj in sys.argv[4:]:
    for e in json.load(open(pj))['result']['authored']:
        a=e['address']; obj=f'{objdir}/{a[:2]}/{a[2:4]}/{a}/{a}.obj'
        if not os.path.exists(obj) or a not in cat or e.get('funclet_offset') is not None: miss+=1; continue
        leaf=e.get('leaf') or e['name']
        # the grader passes the object symbol it graded; resolve a short leaf the way the grader does (substring of a defined function symbol)
        o=OLD.function_relocs(V.OBJDUMP,obj,leaf,cat[a],with_labels=True); w=NEW.function_relocs(V.OBJDUMP,obj,leaf,cat[a],with_labels=True)
        n+=1
        if o==w: same+=1
        else: diff.append((a,leaf,None if o[0] is None else len(o[0]),None if w[0] is None else len(w[0])))
print(f'rows compared {n}, identical {same}, different {len(diff)}, skipped {miss}')
for d in diff: print('  DIFF',*d)
