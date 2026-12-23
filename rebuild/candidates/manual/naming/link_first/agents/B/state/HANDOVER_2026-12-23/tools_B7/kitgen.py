# kitgen.py KDIR : A.txt normalised, identity HAND lines for rows without a line, KIT.tsv made anew from HAND.tsv
import sys,re,subprocess
K=sys.argv[1].rstrip('/')+'/'; W='LANEROOT/p9_b7/wt2/'
A=[]; [A.append(a) for a in open(K+'A.txt').read().split() if a not in A]; open(K+'A.txt','w').write(' '.join(A)+'\n')
S={l.split('\t')[0]:l.split('\t')[1] for l in open(W+'rebuild/oracles/self_symbols.tsv') if '\t' in l}
H=[l.split('\t') for l in open(K+'HAND.tsv').read().rstrip('\n').split('\n')]; H=[H[0]]+[q for q in H[1:] if q[0] in A]
seen=set(); H=[q for q in H if not (tuple(q) in seen or seen.add(tuple(q)))]
for a in A:
    if any(q[0]==a for q in H[1:]): continue
    m=re.search(r'^// Leaf: (\S+)',open(K+'p/%s.cpp'%a).read(),re.M); o=S.get(a) or m[1]; assert m is None or m[1] in o,(a,o,m and m[1]); H.append([a,o,o,a]); print('identity',a)
open(K+'HAND.tsv','w').write('\n'.join('\t'.join(q) for q in H)+'\n')
G={}
for q in H[1:]:
    if q[1]==q[2]: continue   # identity rows stand in HAND.tsv only
    G.setdefault(('self' if q[0]==q[3] else 'binder',q[3],q[2]),[]).append(q[0])
T=['address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags']
for (k,t,n),r in G.items(): T.append('\t'.join([t,'B7',k,k,'hand_port',n,','.join(dict.fromkeys(r)),'']))
open(K+'KIT.tsv','w').write('\n'.join(T)+'\n'); print(len(A),'rows',len(H)-1,'HAND',len(T)-1,'KIT')
