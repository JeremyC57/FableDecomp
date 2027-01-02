"""dis.py ADDR LEN ... : code of Fable.exe with the landed names of call targets; calls.py-like: -c ADDR lists callers"""
import sys,os; A=sys.argv[1:]; sys.argv=['x','x','x']; sys.path[:0]=[os.environ['KEEP'],os.environ['S']+'/oc/pyemu']
import lib7; from capstone import *
md=Cs(CS_ARCH_X86,CS_MODE_32); W=os.environ['W'].rstrip('/')+'/'; SS={}
for l in open(W+'rebuild/oracles/self_symbols.tsv'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1 and len(q[0])==8: SS[q[0]]=q[1]
for i in range(0,len(A),2):
    a=int(A[i],16); n=int(A[i+1],16); print('##',A[i],SS.get('%08x'%a,'')[:150])
    for k in md.disasm(lib7.rd(a,n),a):
        t=''
        if k.op_str.startswith('0x') and k.mnemonic in('call','jmp','push'): t=SS.get('%08x'%int(k.op_str,16),'')[:100]
        print('  %x %s %s   %s'%(k.address,k.mnemonic,k.op_str,t))
