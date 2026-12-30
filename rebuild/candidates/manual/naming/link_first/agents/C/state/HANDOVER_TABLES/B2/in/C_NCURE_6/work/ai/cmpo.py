import sys,glob,os
sys.path.insert(0,'SCRATCH/lanes/CB3/nc6/tst')
from ext import *
import re
nn=lambda s:re.sub('A0x[0-9a-f]{8}','A0x',str(s))
def fns(o):
    d={}
    for y in syms(o):
        if y[2]>0 and y[0][:1] in '?_@' and not y[0].startswith(('??_C','??_7','__real')):
            try:q=fn.fn(o,y[0])
            except Exception:continue
            if q:d[nn(y[0])]=(bytes(q[0]),tuple((a,nn(b),c) for a,b,c in q[1]))
    return d
M='SCRATCH/lanes/CB3/nc6/mv/'
if __name__=='__main__':
  for r in sys.argv[1:]:
    B,C=fns(M+r+'.base.obj'),fns(M+r+'.cut.obj');print(r,len(B),len(C),'gone',[x[:60] for x in B if x not in C],'new',[x[:60] for x in C if x not in B],'changed',[(x[:70],len(B[x][0]),len(C[x][0])) for x in B if x in C and B[x]!=C[x]])
