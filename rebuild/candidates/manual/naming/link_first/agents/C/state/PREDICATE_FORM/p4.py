import os,sys; sys.path.insert(0,os.environ['S']+'/tmp1/pr')
from p3 import *
def dm(n,big=0): return ''.join('int ZN%d(int a) { return a * %d + 7%s; }\n'%(i,i+3,''.join(' + (a >> %d) * %d'%(k%31,k+i) for k in range(big))) for i in range(n))
J=[]
for n,b in ((100,0),(1000,0),(4000,0),(300,60)):
    J.append(('d%d_%d'%(n,b),A,t(SA,LT+IA,TD+Q['G']+dm(n,b)),F0))
J.append(('opt',A,t(SA,LT+IA,TD+Q['G']+'#pragma optimize("",off)\nint ZN(int a) { return a; }\n#pragma optimize("",on)\n'),F0))
J.append(('late',A,t(SA,LT+IA,TD).replace('namespace {\n// Scaff',Q['G'].replace('NScript::CPredicateBase* ZG','} NScript::CPredicateBase* ZG')+dm(50)+'namespace NScript { namespace {\n// Scaff',1),F0))
rep(J)
