# usage: slotscreen.py SLOT_TABLE_CHANGES.tsv OUT_ok.tsv  -- keep add lines whose target has no other landed self / bound spelling
import sys,collections
selfs=collections.defaultdict(set); bind=collections.defaultdict(set)
for l in open('rebuild/oracles/self_symbols.tsv').read().splitlines()[1:]:
    q=l.split('\t')
    if len(q)>1: selfs[q[0].lower()].add(q[1])
for l in open('rebuild/oracles/reloc_bindings.tsv').read().splitlines()[1:]:
    q=l.split('\t')
    if len(q)>1: bind[q[1].lower()].add(q[0])
ls=open(sys.argv[1]).read().splitlines(); ok=[]
for l in ls[1:]:
    q=l.split('\t'); o=(selfs[q[2].lower()]|bind[q[2].lower()])-{q[1]}
    if o: print('CONFLICT',q[1][:70],q[2],'has',[x[:60] for x in o])
    else: ok.append(l)
open(sys.argv[2],'w').write('\n'.join([ls[0]]+ok)+'\n'); print('ok',len(ok),'of',len(ls)-1)
