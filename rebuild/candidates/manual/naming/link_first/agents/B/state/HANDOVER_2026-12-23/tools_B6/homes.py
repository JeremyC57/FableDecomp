"""homes.py kNN : own symbol's linkage at HEAD (l/h) and now (l/n) for each thin row; prints strong->pick-any homes"""
import sys,re,glob,os,subprocess
K='LANEROOT/p9_b6/'+sys.argv[1]+'/'; NA=lambda s:re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s)
H={}
for l in open(K+'HAND.tsv').read().split('\n')[1:]:
    q=l.split('\t')
    if len(q)==4 and q[0]==q[3]: H[q[0]]=(q[1],q[2])
def sy(o): return {NA(l.split()[1]):l.split()[0] for l in subprocess.run(['python3',K+'../tools/syms.py',o],capture_output=True,text=True).stdout.splitlines()}
import collections
R=collections.defaultdict(list)
for f in sorted(glob.glob(K+'thin/*.cpp')):
    a=os.path.basename(f)[:-4]
    leaf=re.search(r'// Leaf: (\S+)',open(f,encoding='utf-8',errors='replace').read())[1]
    o,n=H.get(a,(leaf,leaf)); h=sy(K+f'l/h/{a}.obj'); m=sy(K+f'l/n/{a}.obj')
    R[h.get(NA(o),'?'),m.get(NA(n),'?')].append('0x'+a.upper())
for k,v in R.items(): print(k,len(v),', '.join(v))
