import re
R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_PGUI_1/'
t=open(R+'et/00437500.cpp').read(); P=re.findall(r'#pragma comment\(linker.*\n',t); i=t.index(P[0]); rest=t.replace(''.join(P),''); 
g=[p for p in P if 'GetDef@V' in p]; o=[p for p in P if p not in g]
for n,l in (('x1',g+o),('x2',o+g),('x3',P[::-1]),('x4',g+g+o)): open(R+'et/%s.cpp'%n,'w').write(rest[:i]+''.join(l)+rest[i:])
import shutil
for n in('x1','x2','x3','x4'): shutil.copy(R+'e/00437500.obj',R+'e/%s.obj'%n)
