import sys,os,itertools; sys.path.insert(0,os.environ['L']+'/v12/mv'); from d import *
T=open(V12+'x/00e96660.cpp').read().split('\n'); leaf=leafof('\n'.join(T)); fl=sys.argv[1].split()
R=[i for i,l in enumerate(T) if 'return _Fail_Val.Return();' in l]
BAR=next(i for i,l in enumerate(T) if 'CreatePhysicalBarrier' in l); OFF=[i for i,l in enumerate(T) if '_OFF"' in l]; END=max(i for i,l in enumerate(T) if l=='}')
MV=next(i for i,l in enumerate(T) if 'SpeechMovie speech' in l)
def mk(S,depth={}):
    o=[]
    for i,l in enumerate(T):
        if i in S: o+=['#pragma inline_depth(%d)'%depth.get(i,0),l.replace('return _Fail_Val.Return();','return;'),'#pragma inline_depth()']
        else: o.append(l)
    return '\n'.join(o)
r0=set(R[1:])
C={'ret':r0,'ret+bar':r0|{BAR},'ret+end':r0|{END},'ret+bar+end':r0|{BAR,END},'all0':r0|{BAR,END,*OFF},'bar+end+off':{BAR,END,*OFF},'end':{END},'bar':{BAR}}
V=[(k,mk(s)) for k,s in C.items()]+[('off1',mk(C['all0'],{OFF[0]:1,OFF[1]:1})),('off2',mk(C['all0'],{OFF[0]:2,OFF[1]:2}))]
r=allrun([('w/gr%d'%k,t,fl,[V12+'inc']) for k,(n,t) in enumerate(V)],4)
for k,(n,t) in enumerate(V): print(n, r[k][1][:200] if isinstance(r[k][1],str) else cmp('00e96660',V12+'o/w/gr%d/x.obj'%k,leaf,0,False)); open(V12+'x/gr_%s.cpp'%n,'w').write(t)
