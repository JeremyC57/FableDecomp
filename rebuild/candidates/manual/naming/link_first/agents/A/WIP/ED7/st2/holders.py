"""holders.py ADDR.. : every lp5 object that defines the self of ADDR: selection, size (older object set, candidates only)"""
import os,sys,glob,struct,collections
W=os.environ['W']; S=os.environ['S']; A=[a.lower() for a in sys.argv[1:]]
self=collections.defaultdict(set)
for l in open(W+'/rebuild/oracles/self_symbols.tsv',encoding='utf-8',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1 and q[0].lower().replace('0x','') in A: self[q[0].lower().replace('0x','')].add(q[1])
import re
c=open(W+'/rebuild/build_candidates.ps1',encoding='utf-8',errors='replace').read(); src=dict((a.lower(),s) for a,s in re.findall(r"Address = '([0-9a-fA-F]{8})'.*?Source = '([^']*)'",c,re.S))
for a in A:
    if not self[a] and a in src: self[a]|={m for m in re.findall(r'(?m)^// Leaf: (\S+)',open(W+'/rebuild/src/compiled/'+src[a],encoding='latin1').read())}
want={n.encode():a for a in A for n in self[a]}; out=collections.defaultdict(list)
for p in glob.glob(S+'/lanes/LK2/lp5/obj/*.obj'):
    d=open(p,'rb').read()
    if not any(n in d for n in want): continue
    so,n=struct.unpack_from('<II',d,8); st=so+18*n; i=0; sel={}
    while i<n:
        b=d[so+18*i:so+18*i+18]; v,s,t,cl,na=struct.unpack_from('<IhHBB',b,8); nm=d[st+struct.unpack_from('<I',b,4)[0]:].split(b'\0',1)[0] if b[:4]==b'\0'*4 else b[:8].rstrip(b'\0')
        if cl==3 and na and s>0 and v==0: x=d[so+18*(i+1):so+18*(i+2)]; sel.setdefault(s,(x[14],struct.unpack_from('<I',x,0)[0]))
        if nm in want and s>0 and cl==2: fl=struct.unpack_from('<I',d,20+40*(s-1)+36)[0]; q=sel.get(s,(0,0)); out[want[nm]].append((os.path.basename(p)[:8],('strong' if not fl&0x1000 or q[0]==1 else 'pick'+str(q[0])),q[1]))
        i+=1+na
for a in A: print(a,src.get(a,'-').split('/')[-1][:80],'|',' '.join('%s:%s:%d'%x for x in sorted(out[a])))
