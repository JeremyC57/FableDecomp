import glob,collections,sys
S='/tmp/claude-0/s/912842151751/scratchpad'
pos={}
for i,l in enumerate(open(S+'/wt_coord/rebuild/oracles/link_order.txt')):
    a=l.strip()[:8].lower()
    if a: pos.setdefault(a,i)
size={}
for p in glob.glob(S+'/research/gs/leafrest/part_*.out'):
    for l in open(p,errors='replace'):
        if 'USED by' in l:
            q=l.rstrip('\n').split('\t')
            if len(q)>=5: size[(q[0],q[1],q[-1])]=q[2]
R=set(); nodone=[]
for p in glob.glob(S+'/research/gs/leafrest/part_[0-9][0-9].sel'):
    for l in open(p,errors='replace'):
        q=l.rstrip('\n').split('\t')
        if q[0]=='SEL' and len(q)>=5: R.add(tuple(q[1:5]))
def place(r,h):
    if h not in pos: return 'home not in link order'
    if r not in pos: return 'row not in link order'
    return 'same file' if r==h else 'home first' if pos[h]<pos[r] else 'ROW FIRST'
T=[(k,place(r,h),r,h,size.get((r,h,n),'?'),n) for r,h,k,n in R]
print('used copies that differ',len(T),'rows',len({t[2] for t in T}),'names',len({t[5] for t in T}),'used lines',len(size))
print(collections.Counter((t[0],t[1]) for t in T))
for kind in ('NODUP','NONE'):
    c=collections.defaultdict(list)
    for t in T:
        if t[0]==kind: c[(t[3],t[5])].append(t[2])
    print('==',kind,len(c)); 
    for (h,n),rs in sorted(c.items(),key=lambda x:-len(x[1]))[:int(sys.argv[1])]: print(len(rs),h,n[:120],' '.join(rs[:6]))
c=[t for t in T if t[0]=='ANY' and t[1]!='home first']; print('== ANY not home first',len(c)); [print(*t[1:5],t[5][:120],sep=' ') for t in sorted(c)[:60]]
c=collections.defaultdict(list)
for t in T:
    if t[0]=='ANY' and t[1]=='home first': c[(t[3],t[5])].append(t[2])
print('== ANY home first, by name',len(c)); [print(len(rs),h,n[:110]) for (h,n),rs in sorted(c.items(),key=lambda x:-len(x[1]))[:40]]
open(S+'/research/gs/LEAFREST.tsv','w').write('kind\tplace\trow\thome\tcopy_size\tsymbol\n'+''.join('\t'.join(t)+'\n' for t in sorted(T)))
