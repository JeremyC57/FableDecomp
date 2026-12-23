import os,csv,struct,re,collections as C
S=os.environ['S'];O=S+'/lanes/LK2/out4/'; R=lambda p:list(csv.DictReader(open(p,errors='replace'),delimiter='\t',quoting=csv.QUOTE_NONE))
m=R(S+'/names/moved2.tsv'); want={r['name_used'] for r in m}
al=[]
for l in open(O+'cut/alias.rsp'):
    q=re.match(r'"?/ALTERNATENAME:"?([^=]+)=([^"]+?)"?$',l.strip(),re.I)
    if q: al.append((q[1],q[2]))
want|={a for a,b in al}
hdr=None; D=C.Counter()
with open(S+'/lanes/LK2/lp4/coff.tsv',errors='replace') as f:
    for l in f:
        w=l.rstrip('\n').split('\t')
        for x in w[1:4]:
            if x in want and ('D' in w or 'def' in l or '\tE' in l): D[x]+=1; break
self=C.defaultdict(set)
for l in open(S+'/lanes/LK2/lp4/self.tsv',errors='replace'):
    w=l.rstrip('\n').split('\t'); self[w[1]].add(w[0]) if len(w)>1 else 0
K=C.Counter(); P=C.defaultdict(set)
for r in m:
    n=r['name_used']; rows=self.get(n,set()); v='row at another address' if rows-{r['retail']} and r['retail'] not in rows else 'row here too (shared)' if rows else 'only copies' if D[n] else 'nobody'
    k=(r['kind'],v); K[k]+=1; P[k].add((n,r['retail']))
for k,n in K.most_common(): print(n,'uses',len(P[k]),'pairs',k)
print('alias names',len(al),C.Counter('defined by copies' if D[a] else 'nobody' for a,b in al))
# shared names: retail bytes per row
b=open(S+'/dl/game/Fable The Lost Chapters/Fable.exe','rb').read(); pe=struct.unpack_from('<I',b,60)[0]; n=struct.unpack_from('<H',b,pe+6)[0]; o=pe+24+struct.unpack_from('<H',b,pe+20)[0]; sec=[struct.unpack_from('<IIII',b,o+40*i+8) for i in range(n)]
def rd(a,l):
    for vs,v,rs,po in sec:
        if v<=a-0x400000<v+rs: return b[po+a-0x400000-v:][:l]
plan={}
sz={}
for f in ('exe_third/check/rows.tsv',):
    for l in open(S+'/lanes/LK2/'+f): w=l.rstrip('\n').split('\t'); sz[w[0]]=w[1:]
print(list(sz.items())[:2])
