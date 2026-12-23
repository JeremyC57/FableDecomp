import subprocess,re
R='/opt/fable_lane/p9_b6/'; W=R+'wt3'
def head(a):
    f=subprocess.run(['git','-C',W,'ls-files',f'rebuild/src/compiled/*_{a}.cpp'],capture_output=True,text=True).stdout.strip()
    return subprocess.run(['git','-C',W,'show','HEAD:'+f],capture_output=True,text=True).stdout.replace('\r','')
S='''#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
'''
def cut(t,a,b,new):
    assert t.count(a)==1,(t.count(a),a); i=t.index(a); assert b in t[i:],b; j=t.index(b,i)+len(b); return t[:i]+new+t[j:]
M='#define FABLE_RETAIL_MORPHING_SPRITE_DRAW_PASS29   // the handle\'s constructor is expanded in place\n'
CD='#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_COPY_DECL\n'
I='#include "engine/CEnginePrimitiveHandle.h"\n'
t=head('00485d30'); t=t.replace('#pragma optimize("s", on)\n','',1)
t=cut(t,'class CEnginePrimitiveHandle;\n\nclass CEnginePersistentPrimitiveBase {','            Data->OnLastHandleReleased(this);\n    }\n};\n','')
i=t.index('#include "fable_compiler.h"'); t=t[:i]+S+M+CD+'#include "fable_compiler.h"\n#pragma optimize("t", on)      // the handle\'s inline functions are speed code\n'+I+'#pragma optimize("s", on)\n'+t[i+len('#include "fable_compiler.h"\n'):]
open(R+'k56/c/00485d30.cpp','w').write(t)
t=head('005814e5')
t=cut(t,'#include "engine/CBaseClass.h" ','        Data = 0;\n    }\n};\n','')
i=t.index('#pragma optimize("s", on)\n'); t=t[:i]+S+M+'#pragma optimize("t", on)      // the handle\'s inline functions are speed code\n'+I+t[i:]
open(R+'k56/c/005814e5.cpp','w').write(t)
t=head('005ed940')
t=cut(t,'#ifdef _MSC_VER\n#include "engine/CEnginePersistentPrimitiveBase.h"','Data.Object->NotifyReleased(*this);}\n};\n',S+I)
open(R+'k56/c/005ed940.cpp','w').write(t)
