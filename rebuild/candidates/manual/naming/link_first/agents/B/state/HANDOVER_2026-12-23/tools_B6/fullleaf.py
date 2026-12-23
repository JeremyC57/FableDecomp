"""fullleaf.py kNN [--write] : thin rows whose Leaf line is not the row's whole own name (HAND.tsv owner==target)"""
import sys,re,glob,os
K='LANEROOT/p9_b6/'+sys.argv[1]; w='--write' in sys.argv; own={}
for l in open(K+'/HAND.tsv').read().split('\n')[1:]:
    q=l.split('\t')
    if len(q)>3 and q[0]==q[3]: own[q[0]]=q[2]
n=0
for f in sorted(glob.glob(K+'/thin/*.cpp')):
    a=os.path.basename(f)[:8]; t=open(f).read(); m=re.search(r'^// Leaf: *(.*)$',t,re.M)
    if not m: print(a,'NO LEAF'); continue
    if a not in own: 
        if not re.match(r'[?_]',m[1]) or not m[1].rstrip().endswith('Z'): print(a,'no HAND self, leaf',m[1])
        continue
    if m[1].split(' ')[0]!=own[a]:
        n+=1; pre=own[a].startswith(m[1].strip()); print(a,'short' if pre else 'OTHER',m[1][:70],'|',own[a][:90])
        if w and '?A0x' not in own[a]: open(f,'w').write(t[:m.start(1)]+own[a]+t[m.end(1):])
print(sys.argv[1],n)
