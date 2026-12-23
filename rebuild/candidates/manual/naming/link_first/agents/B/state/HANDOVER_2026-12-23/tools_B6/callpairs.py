"""callpairs.py KDIR OBJDIR [head-suffix new-suffix] : per row, the leaf's own callee names HEAD v new (by call offset order of the leaf section); prints renamed callees that no HAND or KIT line of the kit covers"""
import sys,subprocess,re,os,glob
K,O=sys.argv[1:3]; hs,ns=(sys.argv[3:5]+['.h.obj','.n.obj'])[:2] if len(sys.argv)>4 else ('.h.obj','.n.obj')
H={tuple(l.split('\t')[:4]) for l in open(K+'/HAND.tsv').read().split('\n')[1:] if l}; KT=set()
for l in open(K+'/KIT.tsv').read().split('\n')[1:]:
    q=l.split('\t')
    if len(q)>6:
        for o in q[6].split(','): KT.add((o,q[5]))
def leaf(obj,want):
    o=subprocess.run(['llvm-objdump','-dr','--no-show-raw-insn',obj],capture_output=True,text=True).stdout; cur=None; best={}
    for l in o.split('\n'):
        m=re.match(r'[0-9a-f]+ <(.*)>:',l)
        if m: cur=m[1]; best.setdefault(cur,[]); continue
        m=re.search(r'IMAGE_REL_I386_(REL32|DIR32)\s+(\S+)',l)
        if m and cur: best[cur].append(m[2])
    return best
for f in sorted(glob.glob(K+'/thin/*.cpp')):
    a=os.path.basename(f)[:-4]; h,n=O+'/'+a+hs,O+'/'+a+ns
    if not (os.path.exists(h) and os.path.exists(n)): print(a,'no objects'); continue
    lf=re.search(r'^// Leaf:\s*(\S+)',open(f).read(),re.M)[1]; N=leaf(n,lf); B=leaf(h,lf)
    if lf not in N: print(a,'leaf not in new'); continue
    c=[k for k in B if len(B[k])==len(N[lf])]; old=lf if lf in B else None
    if old is None:
        s=[q for q in H if q[0]==a and q[2]==lf]; old=s[0][1] if s and s[0][1] in B else (c[0] if len(c)==1 else None)
    if old is None: print(a,'? no unique HEAD leaf',[x[:50] for x in B][:4]); continue
    for x,y in sorted(set(zip(B[old],N[lf]))):
        if x!=y and not x.startswith(('$','__real')): print(a,'COVERED' if any(q[0]==a and q[1]==x and q[2]==y for q in H) or (a,y) in KT else 'MISSING',x[:110],'->',y[:110])
