import sys,struct,bisect,collections,glob,re
sys.path.insert(0,'tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit'); import size_stretch as Z
X=Z.Stretch(sys.argv[1],Z.starts('rebuild/manifest/functions.tsv'))
L={}
for l in open('rebuild/oracles/auto-re-candidates.tsv',encoding='utf-8',errors='replace'):
    q=l.split('\t',3)
    if q[0][:1]=='0' or q[0][:2]=='0x':
        try: L[int(q[0],16)]=int(q[2])
        except ValueError: pass
print('lengths',len(L)); ks=sorted(L)
def verdict(a):
    if a%16: return 'not on 16'
    i=bisect.bisect_left(ks,a)
    if i==len(ks) or ks[i]!=a: return 'no length'
    pe=ks[i-1]+L[ks[i-1]]; g=[X.byte(m) for m in range(pe,a)]
    if pe==a: return 'previous function ends at the start'
    if pe>a: return 'overlap'
    if not (len(g)<16 and set(g)=={0xCC}): return 'bytes before are not filler only (%d)'%(len(g)<16)
    e=a+L[a]; t=[X.byte(m) for m in range(e,(e+15)&~15)]
    if not t: return 'filler before; ends on 16'
    return 'all' if set(t)=={0xCC} else 'filler before, not after'
opt=re.compile(r'^\s*#pragma optimize\("s",\s*on\)',re.M); c=collections.Counter(); H={}
for f in glob.glob('rebuild/src/compiled/*/*/*.cpp'):
    a=int(f[-12:-4],16)
    if X.lo<=a<X.hi and a%16==0 and opt.search(open(f,encoding='utf-8',errors='replace').read()): v=verdict(a); c[v]+=1; H.setdefault(v,[]).append('%08x'%a)
print('size pragma rows on 16:',c)
for k in H: print(k,H[k][:6])
print('all manifest on 16:',collections.Counter(verdict(a) for a in X.f if a%16==0))
print('007fc800',verdict(0x7fc800),'005b1546',verdict(0x5b1546),'007fc730',verdict(0x7fc730))
