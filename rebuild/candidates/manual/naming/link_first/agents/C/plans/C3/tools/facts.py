#!/usr/bin/env python3
"""facts.py OUT.json : per entry of SPELLINGS (engine, landed_row in [LO,HI)): demangled diff, proof of both names, other addresses of the used name,
per caller: claim, retail calls/absolutes to the landed row, retail refs to the used name's other addresses, where the source declares the used name."""
import csv,sys,os,re,json,subprocess,collections,struct
W=os.environ['FABLE_ROOT']; os.chdir(W)
sys.path[:0]=[W+'/tools/decomp_pipeline',W+'/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch',W+'/tools/decomp_pipeline/linux_lane/lane_tools/link_first/gen',os.environ['S']]
import naming_status as NS, census_pairs as CP, claims_of as CL
LO,HI=0x980000,0x9E0000
L=W+'/rebuild/candidates/manual/naming/link_first/agents/'
R=[r for r in csv.DictReader(open(L+'C/lists/SPELLINGS.tsv'),delimiter='\t',quoting=3) if r['part']=='engine' and LO<=int(r['landed_row'],16)<HI]
ent=CP.catalog(W); ent={a.replace('0x',''):v for a,v in ent.items()}
rb={a.replace('0x',''):b for a,b in CP.retail_bytes(W).items()}
sets=NS.pdb_sets(); names=NS.pdb_names()
desc={l.split('\t')[0]+'\t'+l.split('\t')[1]:l.split('\t')[2] for l in open('rebuild/oracles/descriptive_names.tsv') if l.count('\t')>=2}
bind=collections.defaultdict(set)
for l in open('rebuild/oracles/reloc_bindings.tsv'):
    q=l.split('\t'); bind[q[0]].add(q[1])
selfs=collections.defaultdict(set); selfof={}
for l in open('rebuild/oracles/self_symbols.tsv'):
    q=l.split('\t')
    if q[1]: selfs[q[1]].add(q[0]); selfof[q[0]]=q[1]
new=CL.newest(['rebuild/candidates/manual/COORDINATION_CLAIMS.tsv'])
def held(a):
    q=new.get(a); return q[1] if q and q[4].strip()=='claimed' else ''
Bplan=collections.defaultdict(list)
for f in sorted(os.listdir(L+'B/plans/lines')):
    for l in list(open(L+'B/plans/lines/'+f))[1:]:
        q=l.rstrip('\n').split('\t')
        if len(q)>=5: Bplan[q[0]].append((f[:-4],q[1],q[2],q[3],q[4]))
def und(ns):
    ns=sorted(ns); o=subprocess.run(['llvm-undname'],input='\n'.join(ns)+'\n',capture_output=True,text=True).stdout.split('\n\n')
    d={}
    for b in o:
        q=b.strip('\n').split('\n')
        if len(q)>=2: d[q[0]]=q[1]
    return d
D=und({r['name_of_the_landed_row'] for r in R}|{r['name_used'] for r in R})
def scope(m):   # (class key path) of a plain mangled name: name, scopes
    q=re.match(r'\?(\?_?[0-9A-Z])?([^@?]*)((?:@[^@?]*)*?)@@',m); return q
def proof(n,a):
    if n in names: return 'pdb:'+'+'.join(sorted(sets.get(n,[])) or ['static'])
    k=a+'\t'+n
    if k in desc: return 'desc:'+desc[k]
    if NS.STANDIN.search(n): return 'standin'
    if NS.is_std(n): return 'std'
    return 'none'
def src(a): return 'rebuild/src/compiled/'+ent[a]['Source'] if a in ent else ''
def rd(p):
    try: return open(p,encoding='utf-8',errors='replace').read()
    except OSError: return ''
def main(out):
    F=[]
    for i,r in enumerate(R):
        t=r['landed_row']; P=r['name_of_the_landed_row']; X=r['name_used']
        e=dict(i=i,t=t,P=P,X=X,dP=D.get(P,''),dX=D.get(X,''),pP=proof(P,t),pX=proof(X,t),held_t=held(t),plan_t=sorted({p[0] for p in Bplan.get(t,[])}),
               bindX=sorted(bind.get(X,())),selfX=sorted(selfs.get(X,())),selfT=selfof.get(t,''),bindP=sorted(bind.get(P,())),callers=[])
        others=[a for a in set(e['bindX'])|set(e['selfX']) if a!=t]
        for c in r['rows_that_use_it'].split():
            b=rb.get(c,b''); cc=CP.retail_refs(c,b,t)
            o={a:sum(CP.retail_refs(c,b,a)) for a in others}
            e['callers'].append(dict(a=c,held=held(c),plan=sorted({p[0] for p in Bplan.get(c,[])}),planhit=[p for p in Bplan.get(c,[]) if p[3]==X or p[2]==t and p[1] not in('self','source','test')],
                calls=cc[0],abs=cc[1],other={a:n for a,n in o.items() if n},src=src(c),size=len(b)))
        F.append(e)
    json.dump(F,open(out,'w'),indent=1)
    print(len(F),'entries',sum(len(e['callers']) for e in F),'uses')
if __name__=='__main__': main(sys.argv[1])
