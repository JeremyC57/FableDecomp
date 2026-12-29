import sys,os,csv,collections
sys.path.insert(0,'tools/decomp_pipeline/linux_lane/lane_tools/coordinator'); import order_link as K
S=os.environ['S']; O=[l.split('\t')[0].strip() for l in open('rebuild/oracles/link_order.txt') if l.strip()]; pos={a:i for i,a in enumerate(O)}; have=set(O)
F={tuple(l.rstrip('\n').split('\t')[:3]) for l in open('rebuild/oracles/link_order_first.tsv')}
memo={}
def ow(a):
    if a not in memo: memo[a]=K.owner(a,have) or a
    return memo[a]
R=[r for i in (0,1,2) for r in csv.DictReader(open(S+'/oc/uc_%d.tsv'%i),delimiter='\t',quoting=csv.QUOTE_NONE)]
bad=('not in retail','form in retail elsewhere, call targets fit','shape only, call targets differ')
c=collections.Counter(); out=[]; seen=set()
for r in R:
    if r['result'] not in bad: c['* '+r['result']]+=1; continue
    h,k=ow(r['home']),ow(r['copy_row'])
    if h==k: c['same object now']+=1; continue
    t=(h,k,r['function'])
    if t in seen: continue
    seen.add(t)
    if t in F: c['listed, still differs, order '+('right' if pos.get(h,1e9)<pos.get(k,-1) else 'WRONG')]+=1; continue
    st='home without a line' if h not in pos else 'copy without a line' if k not in pos else 'right' if pos[h]<pos[k] else 'WRONG'
    c['new, '+st]+=1; out.append((st,h,k,r['function'],r['behaviour'],r['result'],r['places']))
for x in sorted(c.items()): print(x)
open(S+'/oc/pairs_new.tsv','w').write('\n'.join('\t'.join(x) for x in sorted(out))+'\n')
w=[x for x in out if x[0]=='WRONG']; print(collections.Counter(x[5] for x in w)); print(collections.Counter(x[3][:70] for x in w).most_common(12)); q=[x for x in out if 'without' in x[0]]; print(collections.Counter(x[0] for x in q),q[:4])
