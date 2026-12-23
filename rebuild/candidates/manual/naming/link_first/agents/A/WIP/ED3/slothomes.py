"""slothomes.py KIT : every changed class table slot of the kit against the landed row at the address Fable.exe holds there: does that row's own name (// Leaf: line or self_symbols) equal the slot's name?"""
import sys,os,re,glob,struct,subprocess,collections
K=os.environ['KITS']+'/'+sys.argv[1]; W=os.environ['W']; X=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',X,60)[0]; so=pe+24+struct.unpack_from('<H',X,pe+20)[0]
S=[struct.unpack_from('<IIII',X,so+40*i+8) for i in range(struct.unpack_from('<H',X,pe+6)[0])]
def dw(va):
    r=va-0x400000; vs,v,rs,rp=next(s for s in S if s[1]<=r<s[1]+max(s[0],s[2])); return struct.unpack_from('<I',X,rp+r-v)[0]
own=collections.defaultdict(set)
for l in open(W+'/rebuild/oracles/self_symbols.tsv',errors='replace'): q=l.rstrip('\n').split('\t'); own[q[0]].add(q[1])
E=lambda n:n.replace('??_E','??_G'); c=collections.Counter(); at={}
for l in open(K+'/logs/effect.log'):
    q=l.split()
    if len(q)!=5 or not re.fullmatch('[0-9a-f]{8}',q[0]): continue
    a,t,i,h,n=q
    if (a,t) not in at:
        o=subprocess.run(['python3','-B','tools/decomp_pipeline/linux_lane/lane_tools/coordinator/vtgate2.py',os.environ['L']+'/ho_%s/lv/%s/%s/%s/%s.obj'%(sys.argv[1],a[:2],a[2:4],a,a)],capture_output=True,text=True,cwd=W).stdout
        for m in re.finditer(r'(\?\?_7\S+) retail ([0-9a-f]{8})',o): at[(a,m[1])]=int(m[2],16)
    if n=='-' : c['slot gone']+=1; print(a,t,i,'gone',h); continue
    ad='%08x'%dw(at[(a,t)]+4*int(i)); g=glob.glob(W+'/rebuild/src/compiled/*/*/*_%s.cpp'%ad); s=set(own[ad])
    if g: m=re.search(r'^// Leaf:\s*(\S+)',open(g[0],errors='replace').read(),re.M); s|={m[1]} if m else set()
    r='no landed row' if not g else 'home has this name' if E(n) in {E(x) for x in s} else 'home has another name'; c[r]+=1
    if r!='home has this name': print(a,i,ad,n,'|',r,sorted(s)[:2])
print(dict(c))
