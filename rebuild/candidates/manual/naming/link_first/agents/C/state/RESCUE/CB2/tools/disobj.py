"""dis.py OBJ SUBSTR : disassembly of the text section whose symbol holds SUBSTR"""
import sys,os
S='/tmp/claude-0/s/912842151751/scratchpad'; sys.argv,A=[sys.argv[0],'/tmp/x'],sys.argv[1:]
os.environ.setdefault('W',S+'/wt_cb2_g'); os.environ['HT']=S+'/wt_cb2_g'; sys.path.insert(0,S+'/lanes/CB2/tools'); sys.argv=[sys.argv[0],S+'/lanes/CB2/r/x']
import cmpcopies as C, capstone
for k,v in C.sect(A[0]).items():
    if k[1].startswith('.text') and A[1] in str(k):
        rel={q[0]:q[2] for q in v[4]}; raw=v[3] if isinstance(v[3],bytes) else bytes.fromhex(v[3]) if isinstance(v[3],str) else v[3]
        for i in capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32).disasm(raw,0): print('%3x %s %s %s'%(i.address,i.mnemonic,i.op_str,' '.join(n[:80] for o,n in rel.items() if i.address<=o<i.address+i.size)))
        break
