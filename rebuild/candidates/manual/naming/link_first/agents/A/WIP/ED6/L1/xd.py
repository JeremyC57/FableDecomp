"""xd.py ADDR:LEN .. : disassembly of Fable.exe with landed names"""
import os,sys
ARGS=sys.argv[1:]; src=open(os.environ['S']+'/keep/ED6/survey.py').read(); sys.argv=['x','/dev/null']; exec(src[:src.index('def one(p)')])
from capstone import *
SE={}
for l in open(S+'/wt_ed2/rebuild/oracles/self_symbols.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1: SE.setdefault(q[0],q[1])
c=Cs(CS_ARCH_X86,CS_MODE_32)
for x in ARGS:
    a,n=x.split(':'); a=int(a,16); print('== %08x %s'%(a,SE.get('%08x'%a,'')[:110]))
    for i in c.disasm(rd(a,int(n)),a):
        t=i.op_str; m=SE.get('%08x'%int(t,16),'')[:70] if i.mnemonic in('call','jmp') and t.startswith('0x') else ''
        print('%08x %s %s %s'%(i.address,i.mnemonic,t.replace(' ptr',''),m))
