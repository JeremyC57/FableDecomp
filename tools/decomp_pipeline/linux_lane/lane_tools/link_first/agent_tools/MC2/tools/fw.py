import os,sys,struct,capstone,bisect
X='/tmp/claude-0/s/998039617953/scratchpad/dl/debug_owner/FableWin.exe'
d=open(X,'rb').read()
pe=struct.unpack_from('<I',d,0x3c)[0];ns=struct.unpack_from('<H',d,pe+6)[0];oh=struct.unpack_from('<H',d,pe+20)[0]
ib=struct.unpack_from('<I',d,pe+24+28)[0]
secs=[struct.unpack_from('<8sIIII',d,pe+24+oh+i*40) for i in range(ns)]
def rd(va,n):
    r=va-ib
    for nm,vs,rva,rs,rp in secs:
        if rva<=r<rva+vs: return d[rp+r-rva:rp+r-rva+n]
N={}
for l in open('/home/user/FableDecomp/ghidra_out/fablewin_pdb_names.tsv'):
    q=l.rstrip('\n').split('\t')
    if len(q)>=2:
        try: N.setdefault(int(q[0],16),q[1])
        except: pass
ks=sorted(N)
a=int(sys.argv[1],16)
i=bisect.bisect_right(ks,a); end=ks[i] if i<len(ks) else a+0x2000
n=int(sys.argv[2]) if len(sys.argv)>2 else end-a
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
for ins in md.disasm(rd(a,n),a):
    s=f"{ins.address:08x} {ins.mnemonic} {ins.op_str}"
    if ins.mnemonic=='call' and ins.op_str.startswith('0x'):
        t=int(ins.op_str,16)
        b=rd(t,5)
        if b and b[0]==0xe9: t=(t+5+struct.unpack('<i',b[1:5])[0])&0xffffffff
        s+='   ; '+N.get(t,hex(t))
    print(s)
