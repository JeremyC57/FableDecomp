import sys,struct,capstone
d=open(sys.argv[1],'rb').read(); pe=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
S=[struct.unpack_from('<8sIIIIIIHHI',d,o+40*k) for k in range(n)]
def off(v):
    v-=0x400000
    for s in S:
        if s[2]<=v<s[2]+max(s[1],s[3]): return s[4]+v-s[2]
md=capstone.Cs(3,4)
for a in sys.argv[2:]:
    v,l=a.split(':'); v=int(v,16); print('==',a)
    for i in md.disasm(d[off(v):off(v)+int(l)],v): print('  %x %s %s'%(i.address,i.mnemonic,i.op_str))
