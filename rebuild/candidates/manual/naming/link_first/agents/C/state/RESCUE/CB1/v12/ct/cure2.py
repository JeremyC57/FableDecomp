# cure2.py: writes the size copies of the CDefPointer members and of PeekTC<const CTCCarrying> into the row 0x008039A0
import sys
D='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB1/v12/ct/'
def body(d): return '''template<> FABLE_FORCEINLINE void CDefPointer<%(d)s>::Release()
{
    if (Object) {
        CDefPointeeBase* object = Object;
        if (--object->IVRefCount == 0) object->Delete();
        Object = 0;
    }
}
template<> FABLE_FORCEINLINE CDefPointer<%(d)s>::~CDefPointer() { Release(); }
'''%{'d':d}
t=open(D+'keep1/008039a0.cpp').read(); h='#include "engine/NPlayerTargeting.h"\n'; assert t.count(h)==1
t=t.replace(h,'''#include "engine/CDefPointer.h"
class CDefClassBase;
class CTargetingDef;
// Fidelity: scaffolding, not retail. The bodies of engine/CDefPointer.h, compiled for size as their homes 0x00485033, 0x0048550C, 0x004D6954 and 0x004D9947 are;
// the function below still expands them.
#pragma optimize("s", on)
'''+body('CDefClassBase')+body('const CTargetingDef')+'#pragma optimize("", on)\n'+h)
open(D+'src/008039a0.cpp','w').write(t)
