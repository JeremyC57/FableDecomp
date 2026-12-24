import sys,os; sys.path.insert(0,'tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit'); import inline_places as I, capstone
e=I.Exe(os.environ['S']+'/dl/game/Fable The Lost Chapters/Fable.exe',I.rows()); c=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
for a in sys.argv[1:]:
    a=int(a,16); print('== %08x'%a)
    for i in list(c.disasm(e.body(a),a))[:60]: print('  %08x %s %s'%(i.address,i.mnemonic,i.op_str))
