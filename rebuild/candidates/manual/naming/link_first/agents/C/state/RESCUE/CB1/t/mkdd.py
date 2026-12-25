"""mkdd.py FOLDER ADDR PARENT CLASS(::) TABLE BASES 'the constructor|destructor SYMBOL': Option S thin row for a deleting destructor of a UI class"""
import sys,os,subprocess,textwrap
sys.path.insert(0,os.environ['L']+'/t')
from lib import *
D,a,p,c,tab,kind=sys.argv[1:7]
ls=lambda a:subprocess.run(['git','ls-files','rebuild/src/compiled/*_%s.cpp'%a],capture_output=True,text=True).stdout.strip()
assert dw(int(tab,16))==int(a,16),'slot 0'
n=c.split('::')[-1]; m='??_G%s@%s@@UAEPAXI@Z'%(n,'@'.join(reversed(c.split('::')[:-1])))
W=lambda s:(lambda w:['// '+w[0]]+['//   '+x for x in w[1:]])(textwrap.wrap(s,150,break_long_words=False,break_on_hyphens=False))
ln=int(sys.argv[7])
t=W("%s::`scalar deleting destructor'(unsigned int flags) -- run the destructor, free the memory when bit 0 of flags is set"%c)
t+=['// Leaf: '+m]+W('Retail: Fable.exe (TLC, VC7.1) @ 0x%s, %d bytes, `ret 4`. Compiler-generated.'%(a.upper(),ln))
t+=W("Identity (two sources): slot 0 of the class's table 0x%s in Fable.exe (RTTI .?AV%s@%s@@); it calls the destructor of the class and operator delete 0x00BFE9BC."%(tab.upper(),n,'@'.join(reversed(c.split('::')[:-1]))))
t+=W('TU: VC7.1 writes the deleting destructor beside the class\'s table into the file whose code stores the table. This function comes from the file of %s, which is included below with no code of its own here (an Option S thin row).'%kind)
open(D+'/src/%s.cpp'%a,'w').write('\n'.join(t)+'\n#include "../src/compiled/%s"\n'%ls(p)[len('rebuild/src/compiled/'):])
q=D+'/src/compiled/'+ls(p)[len('rebuild/src/compiled/'):]; os.makedirs(os.path.dirname(q),exist_ok=True)
if not os.path.lexists(q): os.symlink(D+'/src/%s.cpp'%p,q)
