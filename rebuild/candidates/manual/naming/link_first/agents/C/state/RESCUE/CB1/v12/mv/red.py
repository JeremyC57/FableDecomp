"""red.py FILE FLAGS..: put inline_depth(0) round every return statement line, then drop them one by one as long as the function stays as with all"""
import sys,os; sys.path.insert(0,os.environ['L']+'/v12/mv'); from d import *
p=V12+sys.argv[1]; fl=sys.argv[2:]; a=os.path.basename(p)[:8]; T=open(p).read().split('\n'); leaf=leafof('\n'.join(T))
R=[i for i,l in enumerate(T) if 'return _Fail_Val.Return();' in l]
def mk(S): 
    o=[]
    for i,l in enumerate(T):
        if i in S: o+=['#pragma inline_depth(0)',l.replace('return _Fail_Val.Return();','return;'),'#pragma inline_depth()']
        else: o.append(l)
    return '\n'.join(o)
def go(Ss):
    r=allrun([('w/red%d'%k,mk(s),fl,[V12+'inc']) for k,s in enumerate(Ss)],4)
    return [(len(x) and r[k][1] if isinstance(r[k][1],str) else cmp(a,V12+'o/w/red%d/x.obj'%k,leaf,0,False),{q[:14]+q[40:60]:z for q,z in r[k][1].items() if q[:4] in('??_G','??1C')} if not isinstance(r[k][1],str) else '') for k,x in enumerate(Ss) for x in [str(x)]]
print('all',go([set(R)])[0]); print('none',go([set()])[0]); one=go([{i} for i in R]); 
for i,x in zip(R,one): print(i,x[0])
S=set(R); base=go([S])[0]
for i in R:
    if go([S-{i}])[0]==base: S-={i}
print('left',sorted(S),go([S])[0]); open(p[:-4]+'_red.cpp','w').write(mk(S))
