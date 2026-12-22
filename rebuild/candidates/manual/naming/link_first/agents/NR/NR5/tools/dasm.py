import sys,dos
a=int(sys.argv[1],16); n=int(sys.argv[2],16) if len(sys.argv)>2 else 64
for ins in dos.MD.disasm(dos.rd(a,n),a):
    x=''
    if ins.op_str.startswith('0x') and ins.mnemonic[0] in 'cj':
        t=int(ins.op_str,16)
        if '%08x'%t in dos.T: x=' ; '+dos.nm(t)[:170]
    m='' 
    if '%08x'%ins.address in dos.T and dos.T['%08x'%ins.address][0]: print('---- %x %s'%(ins.address,dos.nm(ins.address)[:200]))
    print('  %x %s %s%s'%(ins.address,ins.mnemonic,ins.op_str,x))
