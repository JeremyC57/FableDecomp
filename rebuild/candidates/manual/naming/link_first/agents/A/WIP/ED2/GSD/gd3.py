"""gd3.py : GetDef kit, part 3 (view4): the two creature actions 00846100 / 00846410 on the shared def headers"""
import os,re,glob,subprocess
W=os.environ['W']; V=os.environ['L']+'/view4/draft/'; os.chdir(W)
g={}; exec(open(os.environ['KEEP']+'/GSD/gd1.py').read().split("for a in '008946e0")[0],g); D=g['D']
D+='''#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CAPPEARANCEMODIFIERDEF_SIZE_BODY   // the pick-any copy = the home 0x0057FF92
#define FABLE_RETAIL_CAPPEARANCEMODIFIERDEF_STATGETTYPENAME
#define FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER   // home 0x0040F020 is a speed copy; the file ends in size mode
#define FABLE_RETAIL_CVECTORMAP_CONST_LOWERBOUND_SPEED_OWNER_PASS27   // 0x004365B0
'''
I='''#define FABLE_RETAIL_C3DVECTOR
#include "engine/C3DVector.h"
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CThingObjectDef.h"
#include "engine/CAppearanceModifierDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CDefClassBase_GetSubDef.h"
'''
OFF='C3DVector offset(velocity.X, velocity.Y, 0.0f);\n'
TAIL='''// The template copies of this object (list<long>, CDefPointer::SetDynamicCast) take the state at the end of the file: size, as at their homes.
#ifdef _MSC_VER
#pragma optimize("", on)
#pragma optimize("s", on)
#endif
'''
def cut(s,a,b):
    i=s.index(a); j=s.index(b,i); return s[:i]+s[j:]
for a in '00846100 00846410'.split():
    f=glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]; s=subprocess.check_output(['git','show','HEAD:'+f],text=True)
    s=cut(s,'class CCharString { public:','class CRightHandedSet;')
    m=re.search(r'// STLport 4.6 _list.c list::remove.*?\n\}\n',s,re.S); rem=m.group(0).replace('template<> void','template<> inline __declspec(noinline) void') if m else ''
    s=cut(s,'struct CDefBase {','class CWorld { public:')
    s=s.replace('#pragma auto_inline(on)\n','',1)
    s=s.replace('class CGameDefinitionManager;\n','').replace('struct CRandomSource {\n};\n',rem)
    s=s.replace('((CDefinitionManager*)(&reinterpret_cast<const CCreatureActionBase*>(this)->PeekDefinitionManager()))->','PeekDefinitionManager().')
    k='#include "stlport/fable_containers.h"'; i=s.index(k); i=s.index('\n',i)+1
    s=s[:i]+D+I+s[i:]
    s=re.sub(r'inline C3DVector operator\+\(const C3DVector& a, const C3DVector& b\).*\n','',s)
    s=re.sub(r'C3DVector offset;\n\s*offset.X = velocity.X;\n\s*offset.Y = velocity.Y;\n',OFF,s)
    s=s.replace('modifier->Slot','modifier->CoversBodyAreaFlags')
    s=re.sub(r'enum ETCInterfaceType \{ \};.*\n','#include "engine/ETCInterfaceType.h"\n',s)
    open(V+a+'.cpp','w').write(s.rstrip('\n')+'\n'+TAIL)
