N='SCRATCH/lanes/CD2/'
h=open(N+'n2/src/00c2d420.cpp').read(); a='int CInstanceManager::GetCurrentInfo('; assert a in h
b=h[h.index(a):]; pre=h[:h.index(a)]
V={}
for ty in('bool','unsigned char','char'):
    V[ty.replace(' ','_')+'_plain']=(ty,b)
    V[ty.replace(' ','_')+'_one']=(ty,b.replace('        if (!m_bPending)\n            return 0;\n    } else {','        return m_bPending;\n    } else {'))
V['bool_var']=('bool','''X CInstanceManager::GetCurrentInfo(long* position, long* loopCount, long* length)
{
    CInstance* instance = GetCurrentInstance();
    bool result = true;
    if (!instance) {
        *length = -1;
        *position = -1;
        *loopCount = 0;
        if (!m_bPending)
            result = false;
    } else {
        *position = instance->GetPosition();
        *length = instance->GetLength();
        *loopCount = instance->GetLoopCount();
    }
    return result;
}
''')
import re
for k,(ty,x) in V.items():
    x=x.replace('int CInstanceManager::GetCurrentInfo(',ty+' CInstanceManager::GetCurrentInfo(').replace('X CInst',ty+' CInst')
    open(N+f'n3/x15/{k}.cpp','w').write('#define TY '+ty+'\n'+pre.replace('#include "libpk/CInstanceManager.h"','#include "CIM.h"')+x)
i=open(N+'n3/t/rebuild/include/libpk/CInstanceManager.h').read(); m=re.search(r'(\w+) GetCurrentInfo\(',i); print(m[0]); i=i.replace(m[0],'TY GetCurrentInfo('); open(N+'n3/x15/CIM.h','w').write(i)
