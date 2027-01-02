import glob; W=__import__('os').environ['W']+'/rebuild/'
f=glob.glob(W+'src/compiled/*/*/*_008d23c0.cpp')[0]; s=open(f).read()
def r(a,b):
    global s; assert s.count(a)==1,(s.count(a),a[:60]); s=s.replace(a,b)
r('#include "engine/CGameScriptThing.h"\n','')
i=s.index('class CCharString { public:'); j=s.index('class CDefString { public:')
s=s[:i]+'#define FABLE_RETAIL_CCHARSTRING\n#include "fable_string.h"\n'+s[j:]
r('#include "engine/CCountedPointer.h"\ntemplate <class T> class CTBase','''#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CGAMESCRIPTTHING
#define FABLE_RETAIL_CGAMESCRIPTTHING_VIRTUALS         // the overrides of table 0x012852CC; this one is slot 35
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/C3DVector.h"
#include "engine/CGameScriptThing.h"
template <class T> class CTBase''')
i=s.index('struct CGameScriptThingMethods : CGameScriptThing {'); j=s.index('    const PointerView* p = reinterpret_cast<const PointerView*>(PThing);')
s=s[:i]+'bool CGameScriptThing::MsgIsPresentedWithItem(CCharString& itemDefName) const\n{\n'+s[j:]
r('reinterpret_cast<const PointerView*>(PThing)','reinterpret_cast<const PointerView*>(&PThing)')
open(f,'w').write(s)
