"""fwdis.py ADDR_HEX...: the calls of a function of FableWin.exe with the names of FableWin.pdb"""
import sys,struct,os
from capstone import *
b=open(os.environ['S']+'/pdb/debug tlc/FableWin.exe','rb').read(); pe=struct.unpack_from('<I',b,0x3c)[0]; ns=struct.unpack_from('<H',b,pe+6)[0]; base=struct.unpack_from('<I',b,pe+52)[0]; o=pe+24+struct.unpack_from('<H',b,pe+20)[0]
S=[struct.unpack_from('<IIII',b,o+40*i+8) for i in range(ns)]; N={}
for l in open(os.environ['W']+'/ghidra_out/fablewin_obj_functions.tsv'):
    q=l.rstrip('\n').split('\t')
    if len(q)>6 and q[2][:1]=='0': N[int(q[2],16)]=(q[6],int(q[3]))
def rd(a,n):
    for vs,va,rs,ro in S:
        if va+base<=a<va+base+vs: return b[ro+a-va-base:ro+a-va-base+n]
def res(a):
    for _ in range(3):
        if a in N: return N[a][0]
        c=rd(a,5)
        if c and c[0]==0xe9: a=a+5+struct.unpack('<i',c[1:])[0]
        else: break
    return hex(a)
for s in sys.argv[1:]:
    a=int(s,16); print(*N[a])
    for x in Cs(CS_ARCH_X86,CS_MODE_32).disasm(rd(a,N[a][1]),a): print('  %x %s %s'%(x.address,x.mnemonic,res(int(x.op_str,16)) if x.mnemonic=='call' and x.op_str.startswith('0x') else x.op_str))
