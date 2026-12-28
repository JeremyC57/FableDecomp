import os,sys; sys.path.insert(0,os.environ['S']+'/tmp1/pr')
from p12 import *
def dz(t,rounds):
    out=[]
    for l in t.split('\n'):
        m=re.match(r'template <> inline void CStep<(\d+)>::Next',l)
        if m and int(m.group(1)) in rounds: out+=['#pragma inline_depth(0)',l.replace('End(alive)','alive.CIsThingAlive::~CIsThingAlive()').replace('End(own)','own.Own::~Own()'),'#pragma inline_depth()']
        else: out.append(l)
    return '\n'.join(out)
if __name__=='__main__':
    J=[]
    P={'A':['','d','3','oe'],'G':['','d','3','','oe'],'H':['','d','','3','','oe'],'I':['','d3','','oe']}
    for a,o in (('00ef6f40',3),('00ef6fe0',4),('00ef7060',5)):
        for k,p in P.items():
            for own0 in (0,1):
                q=[x.replace('e','') if o==3 else x for x in p]
                r={i+2 for i,x in enumerate(q) if 'd' in x or (own0 and 'o' in x)}
                J.append(('13_%s%d'%(k,own0),a,dz(src2(o,q,'c'),r),F0))
    rep(J)
