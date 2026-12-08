# pairs.py <lvw root> <payload.json>... [--targets t1,t2]: (row, symbol, retail target) for every relocation of each row's graded function
# (reloc_identity.check on the kept objects; retail bytes from FABLE_EXE). Without --targets prints all pairs.
import sys,os,json,glob,re
W=os.environ['W']; sys.path.insert(0,W+'/tools/decomp_pipeline')
import csv; csv.field_size_limit(10**9)
import reloc_identity as RI
args=sys.argv[1:]; tg=None
if '--targets' in args:
    i=args.index('--targets'); tg={int(x,16) for x in args[i+1].split(',')}; del args[i:i+2]
root=args[0]; pls=args[1:]
cat={}
for l in open(W+'/rebuild/oracles/auto-re-candidates.tsv').read().splitlines()[1:]:
    q=l.split('\t'); cat[q[0].lower()]=q
exe=os.environ['FABLE_EXE']
for p in pls:
    for e in json.load(open(p))['result']['authored']:
        a=e['address'].lower(); f=glob.glob(f'{root}/**/{a}/{a}.obj',recursive=True)
        if not f: print(a,'NOOBJ',sep='\t'); continue
        n=int(cat[a][2]) if a in cat and cat[a][2].isdigit() else None
        if n is None:
            print(a,'NOLEN',sep='\t'); continue
        retail=RI.retail_bytes(exe,int(a,16),n)
        hard,warn,pairs=RI.check(W,'objdump',f[0],e['leaf'],a,retail)
        if not pairs and warn: print(a,'WARN',warn[0][:80],sep='\t')
        for off,kind,sym,t in pairs:
            if tg is None or t in tg: print(a,sym,'%08x'%t,sep='\t')
