import sys,os,capstone
sys.path.insert(0,'tools/decomp_pipeline/linux_lane/lane_tools/coordinator'); from objeq_rename import coff
secs,syms=coff(sys.argv[1]); d=[s for s in syms.values() if s['name']==sys.argv[2] and s['sec']>0][0]; s=secs[d['sec']-1]
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
for i in md.disasm(s['raw'],0): print('%04x %s %s'%(i.address,i.mnemonic,i.op_str))
