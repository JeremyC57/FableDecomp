import struct,sys,re,collections as C,capstone
S=sys.argv[1]; X=open(S+'/dl/game/Fable The Lost Chapters/Fable.exe','rb').read(); pe=struct.unpack_from('<I',X,60)[0]; so=pe+24+struct.unpack_from('<H',X,pe+20)[0]
vs,v,rs,rp=struct.unpack_from('<IIII',X,so+8); base=v+0x400000; T=X[rp:rp+rs]
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
cat=set()
for l in open('rebuild/oracles/self_symbols.tsv',errors='replace'): cat.add(l.split('\t')[0].lower())
import glob
for g in glob.glob('rebuild/src/compiled/*/*/*.cpp'): cat.add(g[-12:-4])
R=[(0x401000,0xbfe000,'game code'),(0xbfe000,0xc09000,'C runtime and libraries'),(0xc09000,0xc80000,'sound library'),(0xc80000,0xcd0000,'other libraries'),(0xcd0000,0x120f000,'script code'),(0x120f000,0x1300000,'unwind blocks, start-up and exit')]
n=C.Counter(); b=C.Counter(); st=C.Counter(); small=C.Counter(); landed=0
out=open(S+'/oc/gap_starts.tsv','w')
for l in open(S+'/names/gaps.tsv'):
    a,sz,k,_=l.split('\t'); 
    if k!='code?': continue
    a=int(a,16); sz=int(sz); r=next(x[2] for x in R if x[0]<=a<x[1]); n[r]+=1; b[r]+=sz; d=T[a-base:a-base+sz]
    p=0
    for m in list(re.finditer(rb'\xcc+|\x90{3,}',d))+[None]:
        e=m.start() if m else len(d); s=a+p
        if e-p>=1 and (s%16==0 or p==0) and (m is None or (a+m.end())%16==0):
            q=d[p:e]; I=list(md.disasm(q,s)); ok=I and I[-1].address+I[-1].size==s+len(q) and I[-1].mnemonic in('ret','jmp')
            if ok:
                if '%08x'%s in cat: landed+=1
                else: st[r]+=1; small[r]+=len(q); out.write('%08x\t%d\t%s\n'%(s,len(q),r))
            p=m.end() if m else p
print('%-36s %7s %9s %9s %9s'%('area','pieces','bytes','starts','bytes'))
for x in R: print('%-36s %7d %9d %9d %9d'%(x[2],n[x[2]],b[x[2]],st[x[2]],small[x[2]]))
print('total',sum(n.values()),sum(b.values()),sum(st.values()),sum(small.values()),'landed since',landed)
