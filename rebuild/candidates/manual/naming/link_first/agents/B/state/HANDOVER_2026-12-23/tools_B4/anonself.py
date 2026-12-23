# anonself.py OUT HAND.tsv : after prep. The old name of a HAND line with an anonymous namespace takes the ?A0x hash that prep read for that row
# (head_pairs.json), so that the builder sees one self pair and not a self line plus a call pair.
import sys,re,json
O,H=sys.argv[1:]; P=json.load(open(O+'/_work/head_pairs.json'))['pairs']; N=lambda s:re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s); L=open(H,encoding='utf-8').read().split('\n'); n=0
for i,l in enumerate(L):
    q=l.split('\t')
    if len(q)<4 or '?A0x' not in q[1]: continue
    c={x[0] for x in P.get(q[0],[]) if N(x[0])==N(q[1])}; s=P.get(q[0]+'#self') or ''
    if s and N(s)==N(q[1]): c={s}
    if len(c)==1 and q[1] not in c: q[1]=c.pop(); L[i]='\t'.join(q); n+=1
if n: open(H,'w',encoding='utf-8').write('\n'.join(L)); print('anonself: %d old names take the hash of prep'%n)
