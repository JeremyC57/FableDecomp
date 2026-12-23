"""relname.py KDIR OBJDIR [suffix]: every relocation of each row's own function: the NAME in the new object against the name that retail's target has after the kit
(self_symbols.tsv with the KIT.tsv self lines on top, not reloc_bindings.tsv). OK / DIFF (another landed name stands there) / NOSELF (no landed row at the target; table lines shown)"""
import sys,os,re,glob,struct,subprocess
R='LANEROOT/p9_b6/'; K,O=sys.argv[1:3]; sx=sys.argv[3] if len(sys.argv)>3 else '.n.obj'
d=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',d,60)[0]; ns=struct.unpack_from('<H',d,pe+6)[0]; so=pe+24+struct.unpack_from('<H',d,pe+20)[0]
S=[struct.unpack_from('<IIII',d,so+40*i+8) for i in range(ns)]
def at(va):
    r=va-0x400000
    for vs,v,rs,rp in S:
        if v<=r<v+rs: return struct.unpack_from('<I',d,rp+r-v)[0]
W=os.environ.get('RELNAME_TREE',R+'wt3')+'/rebuild/oracles/'
SELF={l.split('\t')[0]:l.split('\t')[1] for l in open(W+'self_symbols.tsv',encoding='utf-8') if l.count('\t')>1}
TAB={}
for l in open(W+'reloc_bindings.tsv',encoding='utf-8'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1: TAB.setdefault(q[0],set()).add(q[1].lower())
for l in open(K+'/KIT.tsv').read().split('\n')[1:]:
    q=l.split('\t')
    if len(q)>5 and q[2]=='self': SELF[q[0]]=q[5]
cnt={}; NEWN={q[0]:q[2] for q in (l.split('\t') for l in open(K+'/HAND.tsv').read().split('\n')[1:] if l) if q[0]==q[3]}
for f in sorted(glob.glob(K+'/thin/*.cpp')):
    a=os.path.basename(f)[:-4]; o=f'{O}/{a}{sx}'; lf=NEWN.get(a) or re.search(r'^// Leaf:\s*(\S+)',open(f).read(),re.M)[1]
    t=subprocess.run(['llvm-objdump','-dr',o],capture_output=True,text=True).stdout; cur=None; hit=0; code={}
    for l in t.split('\n'):
        m=re.match(r'[0-9a-f]+ <(.*)>:$',l)
        if m: cur=m[1]; hit|=cur==lf; continue
        if cur!=lf: continue
        m=re.match(r'\s*([0-9a-f]+): ((?:[0-9a-f]{2} )+)',l)
        if m:
            for i,b in enumerate(m[2].split()): code[int(m[1],16)+i]=int(b,16)
            continue
        m=re.search(r'([0-9a-f]+):\s+IMAGE_REL_I386_(REL32|DIR32)\s+(\S+)',l)
        if not m: continue
        off,k,n=int(m[1],16),m[2],m[3]; va=int(a,16)+off; raw=at(va); add=struct.unpack('<i',bytes(code[off+i] for i in range(4)))[0] if all(off+i in code for i in range(4)) else 0
        tg=(va+4+raw if k=='REL32' else raw-add)&0xffffffff; tg-=add if k=='REL32' else 0; T='%08x'%tg
        if n.startswith(('$L','.')): continue
        s=SELF.get(T); g='OK' if s==n else 'DIFF' if s else 'NOSELF'; cnt[g]=cnt.get(g,0)+1
        w=sorted(TAB.get(n,())); 
        if g!='OK' or (w and T not in w): print(a,'%03x'%off,T,g,n[:110],'| self',(s or '-')[:110],'| table',','.join(w) or '-')
    if not hit: print(a,'LEAF NOT IN OBJECT',lf)
print(cnt)
