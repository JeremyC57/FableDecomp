# hdr4.py: on top of edits4.patch: 0x0073A5D0 takes engine/CModeDragonBase.h (it declares no destructor), 0x008D70A0 engine/NCreatureMode_CModeDragonFlyingBase.h
import glob,re
P=lambda a:glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]
def cut(a,L):
    p=P(a); s=open(p,newline='').read()
    for o,n in L:
        k=len(re.findall(o,s,re.S|re.M)); assert k==1,(a,o[:50],k); s=re.sub(o,lambda m:n,s,flags=re.S|re.M)
    open(p,'w',newline='').write(s)
cut('0073a5d0',[(r'^namespace NCreatureMode \{\nstruct (__declspec\(novtable\) )?CModeDragonBase .*?^\};\n+\}\n+',''),
 (r'^#include "fable_string.h"\n','#define FABLE_RETAIL_CMODEDRAGONBASE_MODEBASE\n#include "fable_string.h"\n'),
 (r'^#include "engine/CAnimFilterOfGroup.h"\n','#include "engine/CAnimFilterOfGroup.h"\n#include "engine/CModeDragonBase.h"\n\n'),
 (r'2026-12-23\): CModeBase, CCharString and','2026-12-23): CModeDragonBase, CModeBase, CCharString and')])
cut('008d70a0',[(r'^namespace NCreatureMode \{\nstruct CModeDragonFlyingBase .*?^\};\n\}\n',''),
 (r'^#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS\n#include "engine/CTCCreatureModeManager.h"\n','#define FABLE_RETAIL_C3DVECTOR\n#define FABLE_RETAIL_CMODEDRAGONFLYINGBASE_IMPLICIT_DTOR\n#include "engine/ETCInterfaceType.h"\n#include "engine/NCreatureMode_CModeDragonFlyingBase.h"\n')])
