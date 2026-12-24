import os,re,glob,subprocess
W=os.environ['W']; V=os.environ['L']+'/view4/draft/'; os.makedirs(V,exist_ok=True); os.chdir(W)
D='''#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_CTHINGOBJECTDEF_SIZE_BODY   // the pick-any copy = the home 0x0042B040
'''
I='''#include "fable_string.h"
#include "engine/CSubDefClassBase.h"
#include "engine/CDefPointer.h"
#include "engine/CThingObjectDef.h"
#include "engine/CGameDefinitionManager.h"
'''
for a in '008946e0 00894820 00894950'.split():
    f=glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]; s=subprocess.check_output(['git','show','HEAD:'+f],text=True)
    i=s.index('static FABLE_FORCEINLINE bool DecRefToZero'); k='#pragma auto_inline(on)\n'; j=s.index(k,i)+len(k); s=s[:i]+s[j:]
    s=re.sub(r'class CCharString \{ public:\n    void\* PStringData;\n\};\n','',s)
    for m in re.findall(r'#define (FABLE_RETAIL_\w+)',D): s=re.sub(r'^#define %s[ \t]*\n'%m,'',s,flags=re.M)
    k='#include "fable_compiler.h"\n'; s=s.replace(k,D+k+I,1)
    open(V+a+'.cpp','w').write(s)
