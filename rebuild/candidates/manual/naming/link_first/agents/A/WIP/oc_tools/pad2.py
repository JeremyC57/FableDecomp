import sys,re,glob,collections
sys.path.insert(0,'tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit'); import size_stretch as Z
E=sys.argv[1]; ln=Z.lengths('rebuild/oracles/auto-re-candidates.tsv'); X=Z.Stretch(E,Z.starts('rebuild/manifest/functions.tsv'))
class C:                                   # one read of the exe for all rows
    pass
Z.Stretch=lambda e,s: X
opt=re.compile(r'^\s*#pragma optimize\("s",\s*on\)',re.M); al=[]; c=collections.Counter()
inc=re.compile(r'^\s*#include\s+"[^"]*src/compiled/[^"]*_([0-9a-f]{8})\.cpp"',re.M)
src={f[-12:-4]:open(f,encoding='utf-8',errors='replace').read() for f in glob.glob('rebuild/src/compiled/*/*/*.cpp')}
def size(a,n=0):
    t=src.get(a,''); m=inc.search(t); return bool(opt.search(t)) or bool(m and n<4 and size(m[1],n+1))
ks0=sorted(ln); Z.sorted=lambda x: ks0 if x is ln else sorted(x)
for a in src:
    v=int(a,16)
    if size(a) and v%16==0 and v in ln and X.lo<v<X.hi:
        k,t,_=Z.pad(E,ln,v,ln[v]); c[k]+=1; k and al.append(a)
print(c,file=sys.stderr)
r=[int(l[:8],16) for l in open('rebuild/oracles/size_stretch.tsv') if l[0]=='0']
print('size_stretch rows that pass',[hex(a) for a in r if Z.pad(E,ln,a,ln[a])[0]],file=sys.stderr)
M=set(X.f); srt=sorted; ks=sorted(ln); Z.sorted=lambda x: ks if x is ln else srt(x); both=0; ps=0
for a in ks:
    if a%16==0 and X.lo<a<X.hi and Z.pad(E,ln,a,ln[a])[0]: ps+=1; both+=a in M and X.measure(a)[0]
print('rows of the exe that pass',ps,'and R1d as well',both,file=sys.stderr)
print(' '.join(sorted(al)))
