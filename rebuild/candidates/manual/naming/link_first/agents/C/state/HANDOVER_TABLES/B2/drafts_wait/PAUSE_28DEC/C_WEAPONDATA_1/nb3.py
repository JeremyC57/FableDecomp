import sys; sys.path.insert(0,'$S/lanes/CD2/lt/w'); import subprocess,os; from sweep import *
PR='#ifdef _MSC_VER\n#pragma optimize("s", on)\n#endif\n'; W0='void NInventory::CTCInventoryBase::UpdateItemStatsForThing(const CThing& thing)\n{\n'
def run(t,fl,tag):
    f=W+'p_%s.cpp'%tag; o=L+'lt/tr/p_%s.obj'%tag; open(f,'w').write(t); r=subprocess.run(['bash',L+'lt/cc.sh',f,o]+fl.split(),capture_output=True,text=True)
    if not os.path.exists(o): return r.stdout[-120:]
    q=subprocess.run(['python3',W+'cmp.py',o],capture_output=True,text=True).stdout.split('\n')[0]; os.remove(o); os.remove(f); return ' '.join(q.split()[1:3])
for b in('f1','f2'):
  T=W0+B[b]+'}\n'
  for nm,t,fl in(('none',pre+T,'/O1 /Oy'),('noneO1Ob2',pre+T,'/O1 /Ob2'),('Os',pre+T,'/Ox /Os'),('before',PR+pre+T,'/O2 /Oy'),('beforeO1',PR+pre+T,'/O1'),('O1Oy-',pre+T,'/O1 /Oy-'),('sg',pre+'#pragma optimize("sg",on)\n'+T,'/O2'),('y-',pre+PR+'#pragma optimize("y",off)\n'+T,'/O2'),('noOb',pre+'#pragma auto_inline(off)\n'+PR+T,'/O2'),('a',pre+PR+'#pragma optimize("a",on)\n'+T,'/O2'),('p',pre+PR+'#pragma optimize("p",on)\n'+T,'/O2')):
    print(b,nm,fl,run(t,fl,b+nm),flush=True)
