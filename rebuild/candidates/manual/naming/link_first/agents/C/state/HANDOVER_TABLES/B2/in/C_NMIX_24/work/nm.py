"""nm.py ROW FROM TO: the function with the names of its calls"""
import sys,struct,re
B='SCRATCH/lanes/CD2/x24/'
from capstone import *
s=open(B+'ctlx.py').read(); exec(s[s.index('def find('):s.index('def run(')])
md=Cs(CS_ARCH_X86,CS_MODE_32); NM=dict(l.rstrip('\n').split('\t') for l in open(B+'names.tsv'))
t=open(B+'why.py').read(); exec(t[t.index('def names(r):'):t.index('C={}')])
r=sys.argv[1]; a,b=int(sys.argv[2],16),int(sys.argv[3],16); R=names(r); c,_=find(open(B+f'obj/n/{r}.obj','rb').read(),NM[r]); X=set(sys.argv[4:])
for z in md.disasm(bytes(c),0):
    if a<=z.address<b:
        n=next((R[q] for q in range(z.address,z.address+z.size) if q in R),''); n=re.sub(r'\?A?V?\$?','',n)[:34]
        print(('>>' if '%x'%z.address in X else '')+'%x %s %s'%(z.address,z.mnemonic.replace('dword ptr ',''),z.op_str.replace('dword ptr ','')),n,end='|')
