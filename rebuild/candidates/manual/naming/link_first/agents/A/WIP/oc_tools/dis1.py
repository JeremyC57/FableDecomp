import sys; sys.path.insert(0,'tools/decomp_pipeline/linux_lane/lane_tools/coordinator'); import inretail as R, capstone
o,f=sys.argv[1:3]; m=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
for n,c,r in R.functions(o,''):
    if n==f:
        print(o[-12:],len(c)); [print('  %02x %s %s'%(i.address,i.mnemonic,i.op_str)) for i in m.disasm(bytes(c),0)]
