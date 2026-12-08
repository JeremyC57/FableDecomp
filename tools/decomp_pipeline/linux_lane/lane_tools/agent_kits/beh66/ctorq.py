# r1flags.py: for every POOL_BEH class, the default-ctor attrs in Ego_r and FableWin type records (llvm-pdbutil dump -types of the
# repacked PDBs; method/overload-list parsing as agentDEF/gen/pdbcls.py). Writes $A/R1_CTOR_FLAGS.tsv.
import os,re,sys
A=os.environ['A']
P='/home/user/FableDecomp/rebuild/candidates/manual/pending/2026-12-06_alloc_factories/POOL_BEH.tsv'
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
    recs,byname=db; short=os.environ.get("METH") or cls.split("::")[-1]; out=set()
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
dbs={n:load(os.environ['S']+f'/w23/agentBEH/pdbq/{n}_types.txt') for n in('Ego_r','FableWin')}
for cls in sys.argv[1:]:
    print(cls,'|',sorted(ctors(dbs['Ego_r'],cls) or []),'|',sorted(ctors(dbs['FableWin'],cls) or []))
