"""dupanon.py kNN..: HAND/KIT new spellings with an anonymous-namespace hash that reloc_bindings.tsv holds already for that address up to the hash (apply_table refuses the add line, the builder's tracker check then writes no FINDINGS.tsv)"""
import re,sys
N=lambda s:re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s); P='LANEROOT/p9_b6/'
T={}
for l in open(P+'wt2/rebuild/oracles/reloc_bindings.tsv',encoding='utf-8'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1 and '?A0x' in q[0]: T.setdefault((N(q[0]),q[1]),set()).add(q[0])
for k in sys.argv[1:]:
    seen=set()
    for l in open(P+k+'/HAND.tsv').read().split('\n')[1:]:
        q=l.split('\t')
        if len(q)<4 or '?A0x' not in q[2]: continue
        key=(N(q[2]),q[3]); gone={(N(x.split('\t')[1])) for x in open(P+k+'/HAND.tsv').read().split('\n')[1:] if x.count('\t')>2 and x.split('\t')[1]==q[1]}
        if key in T and q[2] not in T[key]: print(k,'DUP AT HEAD',q[0],q[3],q[2][:90],'same' if N(q[1])==N(q[2]) else '')
        if key in seen: print(k,'TWICE IN KIT',q[0],q[3],q[2][:90])
        seen.add(key)
