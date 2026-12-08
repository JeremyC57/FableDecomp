# r1flags.py: for every POOL_BEH class, the default-ctor attrs in Ego_r and FableWin type records (llvm-pdbutil dump -types of the
# repacked PDBs; method/overload-list parsing as agentDEF/gen/pdbcls.py). Writes $A/R1_CTOR_FLAGS.tsv.
import os,re,sys
A=os.environ['A']
P='/home/user/FableDecomp/rebuild/candidates/manual/pending/2026-12-06_alloc_factories/POOL_BEH.tsv'
rows=[l.rstrip('\n').split('\t') for l in open(P)][1:]
def load(f):
    txt=open(f,errors='replace').read(); recs={}
    for m in re.finditer(r"^ *0x([0-9A-F]+) \| (LF_\w+) \[size = \d+\](.*?)(?=^ *0x[0-9A-F]+ \| LF_|\Z)",txt,re.M|re.S):
        recs[int(m.group(1),16)]=(m.group(2),m.group(3))
    byname={}
    for k,(t,b) in recs.items():
        if t in("LF_CLASS","LF_STRUCTURE"):
            n=re.match(r" `([^`]*)`",b)
            if n and "forward ref" not in b: byname.setdefault(n.group(1),[]).append(k)
    return recs,byname
def nargs(recs,ti):
    b=recs.get(ti,("",""))[1]
    m=re.search(r"# args = (\d+)",b); n=int(m.group(1)) if m else -1
    pl=re.search(r"param list = 0x([0-9A-F]+)",b); args=[]
    if pl: args=re.findall(r": `([^`]*)`",recs.get(int(pl.group(1),16),("",""))[1])
    return (n,','.join(args))
def ctors(db,cls):
    recs,byname=db; short=cls.split('::')[-1]; out=set()
    ks=byname.get(cls,[])
    if not ks: return None
    for k in ks:
        b=recs[k][1]; fl=int(re.search(r"field list: 0x([0-9A-F]+)",b).group(1),16); fb=recs[fl][1]
        for m in re.finditer(r"- (LF_ONEMETHOD|LF_METHOD) \[name = `([^`]*)`([^\n]*)\n(?: +type = 0x([0-9A-F]+)[^\n]*attrs = ([^\n]*))?",fb):
            kind,name,rest,ty,attrs=m.groups()
            if name!=short: continue
            if kind=="LF_METHOD":
                ol=int(re.search(r"overload list = 0x([0-9A-F]+)",rest).group(1),16)
                for mm in re.finditer(r"type = 0x([0-9A-F]+), vftable offset = [-\d]+, attrs = ([^\]]*)\]",recs[ol][1]):
                    out.add((nargs(recs,int(mm.group(1),16)),mm.group(2).strip()))
            else:
                out.add((nargs(recs,int(ty,16)) if ty else -1,(attrs or '').strip()))
    return out
dbs={n:load(f'{A}/pdbq/{n}_types.txt') for n in('Ego_r','FableWin')}
def flag(db,cls,shape):
    c=ctors(db,cls)
    if c is None: return 'class not found'
    if not c: return 'no ctor in field list'
    # the ctor Alloc calls: tailjmp/inline call with no args except NCreatureMode (CThing&) -> pick by arity
    # the ctor Alloc calls: every overload except the copy ctor (one argument `const <cls>&`)
    sel=[f'{a} ({sig[1]})' for sig,a in c if not (sig[0]==1 and sig[1] in (f'const {cls}&',f'{cls} const&'))]
    return '; '.join(sorted(set(sel))) or 'only copy ctor'

out=['address\tclass\tshape\tctor_address\tEgo_r_flag\tFableWin_flag\tverdict']
for r in rows:
    a,cls,shape,ct=r[0],r[2],r[4],r[6].split(';')[-1] if r[6] else ''
    # ctor address: last landed callee whose name is the ctor
    names=r[8].split(';') if len(r)>8 else []; cals=r[6].split(';') if r[6] else []
    ctor='-'
    for ad,nm in zip(cals,names):
        if nm.endswith('::'+cls.split('::')[-1]): ctor=ad
    e=flag(dbs['Ego_r'],cls,shape); f=flag(dbs['FableWin'],cls,shape)
    cg=lambda s:'compiler-generated' in s
    v='compiler-generated (both)' if cg(e) and cg(f) else ('compiler-generated (Ego_r only)' if cg(e) and not cg(f) and 'not found' not in f else ('compiler-generated (FableWin only)' if cg(f) and not cg(e) and 'not found' not in e else ('user-declared (both)' if not cg(e) and not cg(f) and 'not' not in e+f else 'see flags')))
    out.append(f'{a}\t{cls}\t{shape}\t{ctor}\t{e}\t{f}\t{v}')
open(A+'/R1_CTOR_FLAGS.tsv','w').write('\n'.join(out)+'\n')
from collections import Counter
print(Counter((l.split('\t')[2],l.split('\t')[-1]) for l in out[1:]))
