# vtq.py <vtaddr> <n>: retail vftable slots with the landed self (self_symbols.tsv, last line wins) and source file (no tracker needed)
import os,sys,struct,glob
W=os.environ['W']; E=open(os.environ['FABLE_EXE'],'rb').read()
pe=struct.unpack_from('<I',E,0x3c)[0]; ns=struct.unpack_from('<H',E,pe+6)[0]; so=pe+24+struct.unpack_from('<H',E,pe+20)[0]
SEC=[struct.unpack_from('<IIII',E,so+40*i+8) for i in range(ns)]
def rd(va):
    rva=va-0x400000
    for vs,va0,rs,ro in SEC:
        if va0<=rva<va0+max(vs,rs): return struct.unpack_from('<I',E,ro+rva-va0)[0]
self={}
for l in open(W+'/rebuild/oracles/self_symbols.tsv'):
    p=l.rstrip('\n').split('\t')
    if len(p)>=2: self[p[0].lower()]=p[1]
vt=int(sys.argv[1],16); n=int(sys.argv[2])
for i in range(n):
    t=rd(vt+4*i); a='%08x'%t
    f=glob.glob(f'{W}/rebuild/src/compiled/*/*/*_{a}.cpp')
    lf='-'
    if f:
        import re
        m=re.search(r'^// Leaf: (\S+)',open(f[0],errors='replace').read(),re.M); lf=m.group(1) if m else '-'
    print(i,a,self.get(a,'-'),'leaf='+lf,os.path.basename(f[0]) if f else 'NOROW')
