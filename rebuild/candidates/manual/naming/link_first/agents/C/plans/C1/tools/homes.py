"""homes.py: two landed rows whose own text names a callee wrongly; edit the home, compile, compare the copies again."""
import sys; sys.path.insert(0,__file__.rsplit('/',1)[0])
from rig import *
def go(h,f,new,row):
    r=build(h,'home',src=new,force=True); 
    if r: print(h,'FAIL',r[-300:]); return
    x,y=funcs(opath(h)),funcs(opath(h,'home')); l=leaf_of(h,x); m=[k for k in funcs(opath(row)) if k.startswith(f)][0]
    print(h,'own',verdict(x[l],y[l]),{(p[2][:70],q[2][:70]) for p,q in zip(x[l].rel,y[l].rel) if p[2]!=q[2]},'copy in',row,verdict(funcs(opath(row))[m],y[m]))
    os.makedirs(ME+'/proven',exist_ok=True); open(f'{ME}/proven/{h}.cpp','w').write(new)
s=source('00e54c50')
import re
n=re.sub(r'struct CRetailVector_CCharString \{.*?\n\};\n','#include "fable_string.h"\n#include "stlport/fable_containers.h"\n',s,flags=re.S).replace('CRetailVector_CCharString','std::vector<CCharString>')
i=re.search(r'^#',n,re.M).start(); n=n[:i]+'#define FABLE_RETAIL_CCHARSTRING\n#define FABLE_RETAIL_STLP_VECTOR_ASSIGN\n'+n[i:]
go('00e54c50','??4CConversation',n,'00e54d10')
s=source('00cdbf10'); n=s.replace('__declspec(noinline) void _M_insert_overflow(','protected:__declspec(noinline) void _M_insert_overflow(',1).replace('void push_back(const T& value){if','public:void push_back(const T& value){if',1)
go('00cdbf10','?push_back@?$vector@VCElement',n,'00cd5170')
