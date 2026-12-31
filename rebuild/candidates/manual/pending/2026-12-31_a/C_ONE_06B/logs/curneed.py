"""curneed.py PART CHANGEDROWS OUT : rows of CHANGEDROWS (changed since the full object set) that define one of the copies of tab/COPY_NOHOME.tsv in any version of $S/orphan_cache, or that the cache does not hold"""
import sys,os,collections
S=os.environ['S']; part,ch,out=sys.argv[1:4]; ch=set(open(ch).read().split()); P={l.split('\t')[1] for l in open('w/%s/tab/COPY_NOHOME.tsv'%part)}
seen=set(); need=set()
for e in os.scandir(S+'/orphan_cache'):
    a=e.name[:8]
    if a not in ch: continue
    seen.add(a)
    if a in need: continue
    for l in open(e.path,encoding='utf-8',errors='replace'):
        q=l.rstrip('\n').split('\t')
        if q[0]=='D' and q[1] in P: need.add(a); break
print(len(ch),'changed',len(seen),'in the cache',len(need),'define a copy',len(ch-seen),'not in the cache'); open(out,'w').write('\n'.join(sorted(need|(ch-seen)))+'\n')
