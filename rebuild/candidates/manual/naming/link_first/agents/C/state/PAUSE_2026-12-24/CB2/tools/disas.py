"""dis.py ADDR[:LEN]...: retail disassembly with landed names of call/jmp targets and data"""
import os,struct,re,sys,capstone
d=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
S=[struct.unpack_from('<IIII',d,o+40*i+8) for i in range(n)]
def rd(v,k):
    r=v-0x400000
    for vs,va,rs,rp in S:
        if va<=r<va+max(vs,rs): return d[rp+r-va:rp+r-va+k]
nm={}
for l in open('rebuild/oracles/self_symbols.tsv'):
    q=l.split('\t'); nm[q[0]]=q[1]
import glob
def name(x):
    a='%08x'%x
    if a in nm: return nm[a]
    g=glob.glob('rebuild/src/compiled/%s/%s/*_%s.cpp'%(a[:2],a[2:4],a))
    if g:
        m=re.search(r'(?m)^// Leaf: (\S+)',open(g[0],errors='replace').read()); return (m.group(1) if m else os.path.basename(g[0]))
    return ''
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
for x in sys.argv[1:]:
    a,_,k=x.partition(':'); print('==',a,name(int(a,16)))
    for i in md.disasm(rd(int(a,16),int(k or 120)),int(a,16)):
        if i.mnemonic=='int3': break
        m=re.search(r'0x([0-9a-f]{6,8})\b',i.op_str); print('  %x'%i.address,i.mnemonic,i.op_str,name(int(m.group(1),16)) if m else '')
        if i.mnemonic in('ret','jmp') and not k: break
