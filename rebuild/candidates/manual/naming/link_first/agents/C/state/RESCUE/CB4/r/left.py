"""left.py [-v]: tables of A's new ALL_FAULTY.tsv whose wrong rows are CB4's (GROUPS2 builder), without the rows of kits already written; by family"""
import csv,glob,os,re,sys,collections
S='/tmp/claude-0/s/912842151751/scratchpad/'; W=S+'wt_coord/'
own={}; 
for l in open(S+'research/sweep/GROUPS2.tsv').read().split('\n')[1:]:
    c=l.split('\t')
    if len(c)>8: own[c[4+0] if re.match('^0[01][0-9a-f]{6}$',c[4]) else c[5]]=(c[1],c[2])
kits=collections.defaultdict(set)
for f in glob.glob(S+'lanes/CB4/in/*/src/*.cpp'): kits[os.path.basename(f)[:8]].add(f.split('/')[-3])
for f in glob.glob(S+'codex_review/kits/*/rows.txt'):
    for r in open(f).read().split(): kits[r].add('K:'+f.split('/')[-2])
res=[]
for c in csv.DictReader(open(W+'rebuild/candidates/manual/naming/link_first/agents/A/table_sweep_2026-12-24/ALL_FAULTY.tsv'),delimiter='\t'):
    o=own.get(c['table'],('?','?')); w=[r for r in c['wrong_rows'].split(',') if r]
    res.append((o,c['table'],c['name'],w))
if __name__=='__main__':
    n=collections.Counter(); rows=collections.defaultdict(set)
    for o,t,m,w in res: n[o]+=1; rows[o].update(w)
    for o in sorted(n): print(o,n[o],'tables',len(rows[o]),'rows; in a kit',sum(1 for r in rows[o] if kits.get(r)))
    if '-v' in sys.argv:
        g=sys.argv[sys.argv.index('-v')+1]
        for o,t,m,w in sorted(res,key=lambda x:-len(x[3])):
            if o!=('CB4',g): continue
            u=[r for r in w if not kits.get(r)]
            if u: print(t,m[4:-6],len(w),'left',len(u),' '.join(u[:14])+(' ..' if len(u)>14 else ''))
