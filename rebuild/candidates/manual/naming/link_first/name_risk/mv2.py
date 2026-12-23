import csv,os,struct,collections as C,glob
S=os.environ['S'];O=S+'/lanes/LK2/out4/';D=S+'/lanes/LK2/lp4/obj/'
R=lambda p:list(csv.DictReader(open(p,errors='replace'),delimiter='\t',quoting=csv.QUOTE_NONE))
mv=R(O+'cut/moved.tsv'); by=C.defaultdict(list)
for r in mv: by[r['object']].append(r)
selfs=C.defaultdict(set); where=C.defaultdict(set)
for l in open(S+'/lanes/LK2/lp4/self.tsv',errors='replace'):
    w=l.rstrip('\n').split('\t')
    if len(w)>1: selfs[w[0]].add(w[1]); where[w[1]].add(w[0])
files={}
for f in os.listdir(D): files.setdefault(f[:8].lower(),f)
def parse(b):
    ns,_,ps,n=struct.unpack_from('<HIII',b,2); st=ps+18*n
    def nm(x): return b[st+struct.unpack('<I',x[4:])[0]:].split(b'\0',1)[0].decode('latin1') if x[:4]==b'\0\0\0\0' else x.rstrip(b'\0').decode('latin1')
    sec=[b[20+40*i:28+40*i].rstrip(b'\0').decode() for i in range(ns)]; own=C.defaultdict(list); i=0
    while i<n:
        o=ps+18*i; v,s,t,c,a=struct.unpack_from('<IhHBB',b,o+8); m=nm(b[o:o+8])
        if s>0 and c in(2,3) and not m.startswith('.'): own[s].append((v,m,c))
        i+=1+a
    return sec,own
out=[];miss=0
for ob,rs in by.items():
    f=files.get(ob[:8].lower())
    if not f: miss+=1; continue
    sec,own=parse(open(D+f,'rb').read())
    for r in rs:
        s=int(r['section']); nm=sec[s-1] if s<=len(sec) else '?'; c=[m for v,m,k in sorted(own[s]) if v<=int(r['offset'],16)]
        fn=c[-1] if c else '?'
        kind='class table' if fn.startswith('??_7') else 'code of the row' if nm.startswith('.text') and fn in selfs.get(ob[:8].lower(),()) else 'code of a helper copy' if nm.startswith('.text') else 'exception data' if nm.startswith('.xdata') else 'other data '+nm
        out.append((kind,ob,fn,r['offset'],r['name'],r['goes_to'],r['retail'],r['why']))
print('missing objects',miss); k=C.Counter(x[0] for x in out)
for a,n in k.most_common():
    s=[x for x in out if x[0]==a]; print(n,a,'| objects',len({x[1] for x in s}),'| name pairs',len({(x[4],x[6]) for x in s}),'| holders',len({x[2] for x in s}))
with open(S+'/names/moved2.tsv','w') as g:
    g.write('kind\tobject\tin\toffset\tname_used\tname_of_retail_row\tretail\twhy\n'); g.writelines('\t'.join(x)+'\n' for x in sorted(out))
c=[x for x in out if x[0]=='code of the row']; print('row code, by reason',C.Counter(x[7] for x in c))
p=C.Counter((x[4],x[5],x[6]) for x in c)
for (a,b,d),n in p.most_common(45): print(n,d,a[:95],'=>',b[:95])
