# tcdiff.py <pairs.txt> <rows...>: table changes implied by a unit's relocation pairs (row, symbol, target per line).
# add: a new pair the table lacks; stale: a table line witnessed by a unit row whose new pairs no longer hold it (rewitness if another unit
# row holds it, else delete). Prints TSV lines action symbol target witness note.
import sys,os,collections
W=os.environ['W']; P=sys.argv[1]; rows=set(a.lower() for a in sys.argv[2:])
new=collections.defaultdict(set)
for l in open(P):
    q=l.rstrip('\n').split('\t')
    if len(q)==3 and q[0] in rows: new[q[0]].add((q[1],q[2].lower()))
tab={}
for l in open(W+'/rebuild/oracles/reloc_bindings.tsv').read().splitlines()[1:]:
    q=l.split('\t'); tab[(q[0],q[1])]=q[2]
allnew=collections.defaultdict(set)
for r,s in new.items():
    for p in s: allnew[p].add(r)
for p,rs in sorted(allnew.items()):
    if p not in tab: print('add\t%s\t%s\t%s\tnew pair'%(p[0],p[1],sorted(rs)[0]))
for p,w in sorted(tab.items()):
    if w in rows and p not in new[w]:
        if p in allnew: print('rewitness\t%s\t%s\t%s\twas %s'%(p[0],p[1],sorted(allnew[p])[0],w))
        else: print('delete\t%s\t%s\t%s\tstale (witness no longer binds it)'%(p[0],p[1],w))
