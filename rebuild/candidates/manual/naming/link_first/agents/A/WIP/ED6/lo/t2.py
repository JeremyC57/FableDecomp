"""t2.py : second trial texts of the leftovers (w/lt2)"""
import glob,os,re
W=os.environ['S']+'/wt_ed2/'; D='w/lt2/'; R=[]
src=lambda a: glob.glob(W+'rebuild/src/compiled/%s/%s/*_%s.cpp'%(a[:2],a[2:4],a))[0]
rt=lambda a: open(src(a),encoding='latin1',newline='').read().replace('\r\n','\n')
def put(a,t):
    q=D+src(a)[len(W):]; os.makedirs(os.path.dirname(q),exist_ok=True); open(q,'w',encoding='latin1',newline='').write(t); R.append(a)
def rep(t,*ps):
    for x,y in ps: assert t.count(x)==1,(t.count(x),x[:60]); t=t.replace(x,y)
    return t
put('00406880','''// Leaf: ?GetDisplayModes@CUserProfileManager@@QBEABV?$vector@VCDisplayModeDesc@@V?$allocator@VCDisplayModeDesc@@@std@@@std@@XZ
'''+'\n'.join(l for l in rt('004093e0').split('\n') if re.match(r'#(define|include)|class \w+;$',l))+'''
inline const std::vector<CDisplayModeDesc>& CUserProfileManager::GetDisplayModes() const { return DisplayModes; }
typedef const std::vector<CDisplayModeDesc>& (CUserProfileManager::*GetDisplayModesFunction)() const;
GetDisplayModesFunction KeepGetDisplayModes() { return &CUserProfileManager::GetDisplayModes; }
''')
H='''#define FABLE_RETAIL_CTHINGBUILDING_PEEKSIMDEF
#define FABLE_RETAIL_CSIMBUILDINGDEF
#include "engine/CThing.h"
#include "engine/CSimBuildingDef.h"
#include "engine/CThingBuilding.h"
#include "engine/CIsHouseLargerThan.h"
inline
#ifdef _MSC_VER
__declspec(noinline)
#endif
bool CIsHouseLargerThan::operator()(const CThingBuilding* a, const CThingBuilding* b) const   // 0x00512410
{
    if (a->PeekPSimDefinition().Get() && b->PeekPSimDefinition().Get())
        return a->PeekPSimDefinition()->LiveSpaces > b->PeekPSimDefinition()->LiveSpaces;
    return false;
}
'''
for a in('005154c0','00517500','0051acf0'):
    t=rt(a); i=t.index('#include "fable_compiler.h"') if '#include "fable_compiler.h"' in t else t.index('struct CRefCounted'); j=t.index('\n};',re.search(r'(class|struct) CIsHouseLargerThan\b[^;{]*\{',t).start())+4; put(a,t[:i]+('#include "fable_compiler.h"\n' if 'fable_compiler' in t else '')+H+t[j:])
for a,p in(('00cd27b4','??1?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@QAE@XZ'),('00cd2c1e','??_G?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@QAEPAXI@Z')):
    put(a,'// Leaf: %s\n#include "../src/compiled/00/cd/%s"\n'%(p,os.path.basename(src('00cd344a'))))
put('0041cfb2',rep(rt('0041cfb2'),('class CManager {\npublic:\n','enum ERRORMESSAGE_TYPE {};\nclass CManager {\npublic:\n') if 'class CManager {\npublic:\n' in rt('0041cfb2') else ('',''),('void ShowErrorMessage(long error);','void ShowErrorMessage(ERRORMESSAGE_TYPE error);'),('inline void' if 0 else 'void CManager::ShowErrorMessage(long error)','inline void CManager::ShowErrorMessage(ERRORMESSAGE_TYPE error)')))
t=rt('00af5090'); m='    particle->ClearAll();\n}\n'; assert t.count(m)==1
U='''
void CParticleSystem::DeleteAllParticles()
{
    std::list<CParticle*>::iterator it = Particles.begin();
    while (it != Particles.end()) {
        ClearParticle(it);
        delete *it;
        it = Particles.erase(it);
        --NoActiveParticles;
    }
    Particles.clear();
    NoActiveParticles = 0;
}
'''
put('00af5090',t.replace(m,m+U)); put('00af56e0',t.replace(m,m+U))
t=rt('00af5430'); m='    decal->ClearAll();\n}\n'; assert t.count(m)==1
U='''
void CParticleSystem::DeleteAllDecals()
{
    std::list<CDecal*>::iterator it = Decals.begin();
    while (it != Decals.end()) {
        ClearDecal(it);
        delete *it;
        it = Decals.erase(it);
        --NoActiveDecals;
    }
    Decals.clear();
    NoActiveDecals = 0;
}
'''
put('00af5430',t.replace(m,m+U)); put('00af5770',t.replace(m,m+U))
# LookFov: one unit
a,b=rt('0092a8a0'),rt('0092ace0'); df=[]; inc=[]
for t in(a,b):
    for l in t.split('\n'):
        if l.startswith('#define') and l not in df: df.append(l)
        if l.startswith('#include') and l not in inc: inc.append(l)
body=lambda t: t[t.rindex('#include'):].split('\n',1)[1]
A=body(a); B=body(b); A=rep(A,('extern float LookFov;','static float LookFov = 0.01f;')); B=re.sub(r'static float LookFov[^\n]*\n','',B)
U='\n'.join(df+inc)+'\n'+A+'\n'+B; put('0092a8a0',U); put('0092ace0',U)
put('007fba20',rt('007fba20').replace('CThingPointerList','list_CThing'))
open(D+'rows','w').write('\n'.join(R)+'\n'); print(len(R),'rows')
