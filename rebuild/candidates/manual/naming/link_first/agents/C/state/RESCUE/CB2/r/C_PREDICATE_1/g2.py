import sys; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_PREDICATE_1'); from grid import *
C=[]; a='00ef6fe0'; t=open(R+'e/%s.cpp'%a).read(); I='#include "engine/CScriptThing.h"\n'
i=t.index('template void End'); tail='}\n}\n'; h=t[:i]
E=lambda k:'template void End(CPredicate_And%d&);\n'%k
K=lambda k:'template CPredicate_And%d* MakeCopy(const CPredicate_And%d&);\n'%(k,k)
DD='template <class T> void Drop(T* p) { delete p; }\n'; X=lambda k:'template void Drop(CPredicate_And%d*);\n'%k
V=lambda k:'template class CPredicate_And<%s, CIsThingAlive>;\n'%('CIsThingAlive' if k==2 else 'CPredicate_And%d'%(k-1))
O={'K3K4':K(3)+K(4),'K3E4K4':K(3)+E(4)+K(4),'K2K3E4K4':K(2)+K(3)+E(4)+K(4),'E2K3E4K4':E(2)+K(3)+E(4)+K(4),'K4K3E4':K(4)+K(3)+E(4),'K4E4K3':K(4)+E(4)+K(3),'E4K3K4':E(4)+K(3)+K(4),
 'X3K4':DD+X(3)+K(4),'X3E4K4':DD+X(3)+E(4)+K(4),'X4K4':DD+X(4)+K(4),'X4':DD+X(4)+K(4)+E(4),'E3K4':E(3)+K(4),'E3E4K4':E(3)+E(4)+K(4),'E2E4K4':E(2)+E(4)+K(4),'E4E2K4':E(4)+E(2)+K(4),'E4E3K4':E(4)+E(3)+K(4),'E4E3E2K4':E(4)+E(3)+E(2)+K(4),'K4E2':K(4)+E(2)+E(4)}
for n,x in O.items(): C.append(('g2/'+n,h+x+tail,[]))
for n,x in (('V3K4',K(4)),('V3E4K4',E(4)+K(4))): C.append(('g2/'+n,h.replace('\nnamespace {\n','\n'+V(3)+'\nnamespace {\n')+x+tail,[]))
go('g2',C)
