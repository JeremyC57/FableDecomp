"""dis.py ADDR... : one-line listing of a function of Fable.exe up to its ret, landed names at calls"""
import os,sys
sys.path.insert(0,os.environ['KEEP']);import prove2 as P;from capstone import *
md=Cs(CS_ARCH_X86,CS_MODE_32);S_=P.selfs([])
for a in sys.argv[1:]:
    a=int(a,16);o=[]
    for i in md.disasm(P.rd(a,400),a):
        t='%s %s'%(i.mnemonic,i.op_str)
        if i.mnemonic in('call','jmp') and i.op_str.startswith('0x'): t+=' <'+(S_.get('%08x'%int(i.op_str,16),'?'))[:60]+'>'
        o.append(t)
        if i.mnemonic=='ret' or i.mnemonic=='int3': break
    print('%08x'%a,S_.get('%08x'%a,'-')[:90],'|',' ; '.join(o))
