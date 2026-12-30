"""unwck.py KIT: every landed row outside rows.txt that includes the source of a kit row (unwind rows, thin rows): is it in MODEL.tsv, and has it the parent's callee pairs in HAND.tsv? A parent that proves as a whole object needs them."""
import os,re,sys
L=os.environ['L']+'/'; K=sys.argv[1]; T=L+'tree/rebuild/src/compiled/'; I=L+f'in/{K}/'
R=open(I+'rows.txt').read().split(); M=set(open(I+'MODEL.tsv').read().split()); H={}
for l in open(I+'HAND.tsv').read().split('\n')[1:]:
    q=l.split('\t')
    if len(q)>3: H.setdefault(q[0],set()).add(tuple(q[1:4]))
n=m=0
for d,_,fs in os.walk(T+'01'):
    for f in fs:
        if not f.endswith('.cpp'): continue
        t=open(os.path.join(d,f),errors='replace').read()
        for x in re.findall(r'include "[^"]*_([0-9a-f]{8})\.cpp"',t):
            if x not in R: continue
            r=f[-12:-4]; n+=1; need={p for p in H.get(x,()) if p[2]!=x}; miss=need-H.get(r,set())
            if r not in M: m+=1; print(r,'of',x,'NOT IN MODEL.tsv')
            elif miss: print(r,'of',x,'has not',len(miss),'of the parent\'s',len(need),'pairs (needed when the parent proves as a whole object)')
print(K,'unwind rows',n,'not in MODEL',m)
