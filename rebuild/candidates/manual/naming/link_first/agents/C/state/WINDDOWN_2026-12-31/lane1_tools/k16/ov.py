# ov.py: t/ov9 tables = HEAD's reloc_bindings.tsv and self_symbols.tsv with the names of C_ONE_09 (called by used.sh)
S='/tmp/claude-0/s/912842151751/scratchpad/'; N=S+'swarm/names1/'; W=S+'wt_coord/rebuild/oracles/'
K=[l.rstrip('\n').split('\t') for l in open(N+'p11/in/C_ONE_16/KIT.tsv')]; new={}
for k in K:
    if len(k)>5: new.setdefault(k[0],set()).add(k[5])
R=[l.split('\t') for l in open(W+'reloc_bindings.tsv').read().split('\n')]
H=[l.rstrip('\n').split('\t') for l in open(N+'p11/in/C_ONE_16/HAND.tsv')]; gone={(h[1],h[3]) for h in H if len(h)>3}
O=['\t'.join(q) for q in R if not(len(q)>2 and (q[0],q[1].lower()) in gone)]+['%s\t%s\tkit'%(n,a) for a,s in new.items() for n in s if '?' in n]
open(N+'k16/ov/rebuild/oracles/reloc_bindings.tsv','w').write('\n'.join(O)+'\n')
s=[l.split('\t') for l in open(W+'self_symbols.tsv').read().split('\n')]; me={k[0]:k[5] for k in K if len(k)>5 and k[2]=='self'}
for q in s:
    if q[0] in me and len(q)>1: q[1]=me[q[0]]
open(N+'k16/ov/rebuild/oracles/self_symbols.tsv','w').write('\n'.join('\t'.join(q) for q in s))
