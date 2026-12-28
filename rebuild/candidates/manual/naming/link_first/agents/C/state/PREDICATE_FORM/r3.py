import os,sys; sys.path.insert(0,os.environ['S']+'/tmp1/pr')
from r2 import *
def dp(n,b=D): return '#pragma inline_depth(%d)\n%s#pragma inline_depth()\n'%(n,b)
P['x']=dp(0); P['y']=dp(1); P['z']=dp(2)
F='__forceinline NScript::CIsThingAlive::~CIsThingAlive() { }\n'
P['X']=dp(0,F); P['Y']=dp(1,F); P['Z']=dp(2,F)
P['a']='#pragma inline_depth(0)\nvoid EndAlive(NScript::CIsThingAlive& a) { a.NScript::CIsThingAlive::~CIsThingAlive(); }\n#pragma inline_depth()\n'
if __name__=='__main__':
    J=[('BC','3'),('BC','13'),('BC','O13'),('GBC','13')]+[('GBC',p+'13') for p in ('x','y','z','X','Y','Z','Da','ya')]
    with cf.ThreadPoolExecutor(4) as e:
        for r in e.map(lambda j: run1('r3_%s_%s'%j,mk2(*j)),J): print(short(r))
