"""same.py ADDR LEN : every place of Fable.exe's code with the same instructions as ADDR (call and jump targets masked), with its landed name"""
import sys,os,re,struct; a=int(sys.argv[1],16); n=int(sys.argv[2],16); sys.argv=['x']*3; sys.path[:0]=[os.environ['KEEP'],os.environ['S']+'/oc/pyemu']
import lib7; W=os.environ['W']; SS={}
for l in open(W+'/rebuild/oracles/self_symbols.tsv'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1 and len(q[0])==8: SS[int(q[0],16)]=q[1]
from capstone import *
md=Cs(CS_ARCH_X86,CS_MODE_32); b=bytearray(lib7.rd(a,n)); pat=b''; 
for i in md.disasm(bytes(b),a):
    r=bytes(i.bytes)
    if r[0] in (0xe8,0xe9) and len(r)==5: pat+=re.escape(r[:1])+b'....'
    else: pat+=re.escape(r)
T=lib7.rd(0x401000,0xe2c000) or b''
for m in re.finditer(pat,T,re.S): x=0x401000+m.start(); print('%08x'%x,SS.get(x,'(no row)')[:170])
