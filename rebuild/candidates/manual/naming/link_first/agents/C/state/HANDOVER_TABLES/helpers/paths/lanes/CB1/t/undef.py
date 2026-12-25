# undef.py OBJ TESTOBJ TESTSRC: names a test link leaves open (undefined, no /alternatename), C runtime names left out
import os,sys,re; sys.path.insert(0,os.environ['L']+'/t')
from neqx import read
D=set();U=set()
for f in sys.argv[1:3]:
    S,Y=read(f)
    for y in Y: (D if y[2]>0 and y[3]!=3 else U if y[2]==0 else set()).add(y[0])
A=set(re.findall(r'/alternatename:([^=\s]+)=',open(sys.argv[3],encoding='latin1').read()))
print('\n'.join(sorted(x for x in U-D-A if not x.startswith(('__imp','_','??2@','??3@','??_U','??_V')))) or 'none')
