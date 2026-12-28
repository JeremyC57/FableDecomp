"""leafall.py OUT.tsv: both runs together; one line per used copy that differs from its home, with kind, place and whether the home defines the same name"""
import glob,collections,re,sys
S='/tmp/claude-0/s/912842151751/scratchpad'; W=S+'/wt_coord/rebuild'
pos={}
for i,l in enumerate(open(W+'/oracles/link_order.txt')):
    a=l.strip()[:8].lower()
    if a: pos.setdefault(a,i)
src={}; leaf={}
for b in open(W+'/build_candidates.ps1',encoding='utf-8-sig').read().split('Address = ')[1:]:
    m=re.search(r"Source = '([^']*)'",b)
    if m:
        try: t=open(W+'/src/compiled/'+m[1],encoding='latin-1').read(3000)
        except OSError: continue
        x=re.search(r'^//\s*Leaf:\s*(\S+)',t,re.M)
        if x: leaf[b[1:9]]=x[1]
def place(r,h):
    if h not in pos: return 'home not in link order'
    if r not in pos: return 'row not in link order'
    return 'home first' if pos[h]<pos[r] else 'ROW FIRST' if pos[h]>pos[r] else 'same file'
T=set(); rows=0
for D in ('leafrest','leaf1'):
    size={}
    for p in glob.glob(S+'/research/gs/%s/part_[0-9][0-9].out'%D):
        for l in open(p,errors='replace'):
            q=l.rstrip('\n').split('\t')
            if 'USED by' in l and len(q)>=5: size[(q[0],q[1],q[-1])]=q[2]
    for p in glob.glob(S+'/research/gs/%s/part_[0-9][0-9].sel'%D):
        for l in open(p,errors='replace'):
            q=l.rstrip('\n').split('\t')
            if q[0]=='SEL' and len(q)>=5:
                _,r,h,k,n=q[:5]; hl=[leaf.get(a,'') for a in h.split(',')]
                T.add((k,'same name' if n in hl else 'bound name',place(r,h),r,h,size.get((r,h,n),'?'),n))
T=sorted(T); c=collections.Counter(t[:3] for t in T)
print(len(T),'copies',len({t[3] for t in T}),'rows'); [print(v,*k,sep=' | ') for k,v in c.most_common()]
open(sys.argv[1],'w').write('# used copies in all landed rows that differ from their home, read 2026-12-28 (heads 6b8.. to c818960e5f; uc_count.py --all with Leaf homes, selof.py). kind: NODUP = a definition of its own, ANY = pick-any; name: same name = the home defines this very symbol (NODUP: LNK2005 in a full link), bound name = only a reloc_bindings line ties it to the home; place: by link_order.txt\nkind\tname\tplace\trow\thome\tcopy_size\tsymbol\n'+''.join('\t'.join(t)+'\n' for t in T))
