import sys; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/tools')
from portlib import *
import re
I=L+'in/C_R3PLAIN_2/src/'; O=L+'in/_try/src/'
for r in ('0063d960','0063db30','0066e985'):
    t=open(I+r+'.cpp').read(); i=t.index('inline __declspec(noinline)'); d=0; k=t.index('{',i)
    j=k
    while True:
        if t[j]=='{': d+=1
        if t[j]=='}':
            d-=1
            if d==0: break
        j+=1
    print(r,t[i:j+1][:1500]); open(O+r+'.cpp','w').write(t[:i]+t[j+1:])
