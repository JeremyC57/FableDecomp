# check.py : positions of COPIES_TO_CURE.tsv against the catalog of W, the five T3 lines of the README present word for word, sizes in DIFFCOPY_OK
import re,os
K='/opt/fable_lane/p9_b7/kch/'; W=os.environ['W']+'/'
L=re.findall(r"Address = '([0-9a-f]{8})'",open(W+'rebuild/build_candidates.ps1',encoding='utf-8-sig').read()); P={a:i+1 for i,a in enumerate(L)}
q=[l.split('\t') for l in open(K+'COPIES_TO_CURE.tsv').read().split('\n')[1:] if l]; assert len(q)==29
for x in q: assert P[x[0]]==int(x[4]),(x[0],P[x[0]],x[4])
assert P['0042d131']==418; print('positions ok',min(int(x[4]) for x in q),max(int(x[4]) for x in q),'0042a990' in P)
T=open(W+'rebuild/candidates/manual/naming/T3_PORT_QUEUE.tsv',encoding='utf-8',errors='replace').read().split('\n'); r=open(K+'README.md').read(); b=r.split('```')[1].strip('\n').split('\n'); assert len(b)==5
for l in b: print(l.split('\t')[0], T.count(l))
o=[l for l in T if '0x009E6530' in l]; print('lines at 009E6530 in the file:',len(o),[l.split('\t')[0] for l in o])
ok=open(K+'DIFFCOPY_OK.txt').read().split('\n',2)[2]; A=re.findall(r'0x([0-9A-F]{8})',ok); s={a.lower() for a in A}; assert s=={x[0] for x in q},s^{x[0] for x in q}; print('DIFFCOPY_OK rows',len(s))
