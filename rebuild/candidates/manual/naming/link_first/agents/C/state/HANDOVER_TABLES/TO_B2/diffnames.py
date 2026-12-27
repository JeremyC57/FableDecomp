import collections,os,re
R='rebuild/oracles/'
n=collections.defaultdict(lambda: collections.defaultdict(set))
for l in open(R+'reloc_bindings.tsv',errors='replace'):
    p=l.rstrip('\n').split('\t')
    if len(p)>=3: n[p[1]][p[0]].add(p[2])
s={}
for l in open(R+'self_symbols.tsv',errors='replace'):
    p=l.rstrip('\n').split('\t')
    if len(p)>=2: s[p[0]]=p[1]
P=os.environ['S']+'/pdb/debug tlc/'
want=set()
D=[]
for a in n:
    if a in s:
        for k,w in n[a].items():
            if k!=s[a]: D.append((a,s[a],k,sorted(w)));want|={k,s[a]}
found=set();pat=re.compile(rb'\?[?A-Za-z0-9_@$]{4,900}')
for f in ('Ego_r','FableWin','Ego_d'):
    d=open(P+f+'.pdb','rb').read()
    for m in pat.finditer(d):
        t=m.group().decode()
        if t in want: found.add(t)
    del d
c=collections.Counter()
o=open(os.environ['S']+'/tmp1/diffnames.tsv','w')
for a,h,k,w in sorted(D):
    kind=('home_pdb' if h in found else 'home_no')+'/'+('caller_pdb' if k in found else 'caller_no')
    c[kind]+=1; o.write('\t'.join((a,kind,h,k,','.join(w)))+'\n')
for k,v in c.most_common(): print(v,k)
