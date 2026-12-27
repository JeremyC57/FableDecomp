"""varcheck.py ROWSFILE : for the variables whose symbols the trial/HEAD objects of the rows bind (data addresses 0x0122B000..0x0143FFFF... of reloc_bindings) list every spelling and every row at the address; '*' = row is in ROWSFILE"""
import sys,re,collections
A=lambda s: re.sub(r'\?A0x[0-9a-f]{8}','?A0x0',s)
rows=set(open(sys.argv[1]).read().split()); want=[x.lower().zfill(8) for x in sys.argv[2:]]
B=collections.defaultdict(lambda: collections.defaultdict(set))
for l in open('rebuild/oracles/reloc_bindings.tsv'):
    q=l.rstrip('\n').split('\t')
    if len(q)>2 and '0129f000'<=q[1]<'014a0000' and not q[0].startswith(('??_C','??_7','??_R')): B[q[1]][A(q[0])].add(q[2])
if len(sys.argv)<3: want=sorted(t for t in B if any(r in rows for v in B[t].values() for r in v))
for t in want:
    for s,v in sorted(B[t].items(),key=lambda x:-len(x[1])): print(t,len(v),s[:110],' '.join(sorted(('*' if r in rows else '')+r for r in v)[:14]))
