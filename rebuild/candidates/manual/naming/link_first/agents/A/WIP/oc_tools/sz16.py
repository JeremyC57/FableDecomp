import glob,re,sys,struct,collections
sys.path.insert(0,'tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit'); import size_stretch as Z
exe=sys.argv[1]; X=Z.Stretch(exe,Z.starts('rebuild/manifest/functions.tsv'))
inc=re.compile(r'^\s*#include\s+"[^"]*src/compiled/[^"]*_([0-9a-f]{8})\.cpp"',re.M); src={}
for f in glob.glob('rebuild/src/compiled/*/*/*.cpp'): src[f[-12:-4]]=open(f,encoding='utf-8',errors='replace').read()
flags={}
import csv
opt=re.compile(r'^\s*#pragma optimize\("s",\s*on\)',re.M); al=0; c=collections.Counter(); hit=[]
for a,t in src.items():
    v=int(a,16)
    if not (X.lo<=v<X.hi) : continue
    if not opt.search(t): continue
    if v%16: c['size mode, start not on 16']+=1; continue
    pad=0
    while X.byte(v-1-pad)==0xCC: pad+=1
    c['size mode, start on 16, filler before' if pad else 'size mode, start on 16, no filler']+=1
    if pad: hit.append((a,pad))
print(c); print(collections.Counter(min(p,16) for _,p in hit)); print(hit[:12])
