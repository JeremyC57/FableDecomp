# pairs.py <groupdir> <which: new|head> : every relocation of each row's function -> (symbol, retail target) from the graded object
# (reloc_identity.check, as the grader). Writes groupdir/PAIRS_<which>.tsv: row symbol target ; and HARD/WARN lines to PAIRS_<which>.notes
import sys,os,re,io,contextlib,json
G,which=sys.argv[1:3]; root='/home/user/FableDecomp'; os.environ.setdefault('FABLE_ROOT',root)
sys.path.insert(0,root+'/tools/decomp_pipeline'); sys.dont_write_bytecode=True
import verify_and_land as V, reloc_identity as R
selfs={}
for l in open(root+'/rebuild/oracles/self_symbols.tsv',errors='replace').read().splitlines()[1:]:
    q=l.split('\t')
    if len(q)>1 and q[1]: selfs[q[0]]=q[1]
pay={e['address']:e for e in json.load(open(f'{G}/{which}/payload.json'))['result']['authored']}
orc={l.split('\t')[0]:l.split('\t') for l in open(f'{G}/{which}/oracle.tsv').read().splitlines()[1:]}
out=['row\tsymbol\ttarget']; notes=[]
for a,e in pay.items():
    obj=f'{G}/w{which}/{a[:2]}/{a[2:4]}/{a}/{a}.obj'
    if not os.path.exists(obj): notes.append(f'{a}\tNO_OBJECT'); continue
    leaf=e['leaf']
    try:
        with contextlib.redirect_stdout(io.StringIO()):
            hard,warn,pairs=R.check(root,V.OBJDUMP,obj,leaf,a,bytes.fromhex(orc[a][3]))
    except Exception as x: notes.append(f'{a}\tEXC\t{x!r}'); continue
    for h in hard: notes.append(f'{a}\tHARD\t{h}')
    for w in warn: notes.append(f'{a}\tWARN\t{w}')
    for sym,tgt in sorted(set((p[2],p[3] if isinstance(p[3],str) else '%08x'%p[3]) for p in pairs)): out.append(f'{a}\t{sym}\t{tgt}')
open(f'{G}/PAIRS_{which}.tsv','w').write('\n'.join(out)+'\n'); open(f'{G}/PAIRS_{which}.notes','w').write('\n'.join(notes)+'\n')
print(which,len(out)-1,'pairs',len(notes),'notes')
