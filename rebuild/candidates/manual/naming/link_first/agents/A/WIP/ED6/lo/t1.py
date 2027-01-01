"""t1.py : first trial texts of the leftovers (w/lt), from HEAD's text"""
import glob,os,re
W=os.environ['S']+'/wt_ed2/'; D='w/lt/'; R=[]
def ed(a,*pairs,**k):
    f=glob.glob(W+'rebuild/src/compiled/%s/%s/*_%s.cpp'%(a[:2],a[2:4],a))[0]; t=open(f,encoding='latin1',newline='').read().replace('\r\n','\n')
    for p in pairs:
        x,y=p[:2]; n=t.count(x); assert n>=1 and (n==1 or len(p)>2),(a,n,x[:70]); t=t.replace(x,y)
    if 'whole' in k: t=k['whole']
    q=D+f[len(W):]; os.makedirs(os.path.dirname(q),exist_ok=True); open(q,'w',encoding='latin1',newline='').write(t); R.append(a)
for a in('00b806e0','00b812f0','00b814b0','00b81640'):
    f=glob.glob(W+'rebuild/src/compiled/00/b8/*_%s.cpp'%a)[0]; t=open(f,encoding='latin1').read(); l=[x for x in t.split('\n') if re.match(r'extern CEngineSimulationManager\*\s+g_pEngineSimulationManager;',x)]; assert len(l)==1,(a,l)
    ed(a,(l[0],'namespace NEngineInternal { extern CEngineSimulationManager* GPSimulationManager; }   // 0x01436E68'),('= g_pEngineSimulationManager;','= NEngineInternal::GPSimulationManager;'))
ed('0092ace0',('static float LookFov','float LookFov'))
for a in('005154c0','00517500','0051acf0'): ed(a,('struct CBuildingSimDefinition {','class CSimBuildingDef { public:'),('CDefPointer<CBuildingSimDefinition> Peek','CDefPointer<const CSimBuildingDef> Peek'))
ed('007751a0',('    void SetStockState(long state);  ','    enum ESTOCK_STATE { STOCKED_YES, STOCKED_NO, STOCKED_DONTKNOW };\n    void SetStockState(ESTOCK_STATE state);  '),('SetStockState(0);','SetStockState(STOCKED_YES);'))
ed('00ab4690',whole='// Leaf: ??_GCVertexShaderInput@@UAEPAXI@Z\n#include "../src/compiled/00/ab/CVertexShaderInput_CVertexShaderInput_00ab3b10.cpp"\n')
ed('00f39d10',whole='''// Leaf: ??_GCSurfaceCompositor@@UAEPAXI@Z
#define FABLE_RETAIL_CRENDERSTATECAPTUREBLOCK_INLINE_DTOR
#include "engine/CSurfaceCompositor.h"
#pragma inline_depth(0)
namespace { void Emit(const CSurfaceCompositor* p) { delete new CSurfaceCompositor(*p); } }
''')
ed('0044a070',('CPlayer* GetPlayer(long number)','CPlayer& GetPlayer(long number)'),('                return Players[i];','                return *Players[i];'),('        return Players[PlayerNeutral];','        return *Players[PlayerNeutral];'),('GetPlayer(i)->Uninitialise','GetPlayer(i).Uninitialise'))
ed('00406880',whole='''// Leaf: ?GetDisplayModes@CUserProfileManager@@QBEABV?$vector@VCDisplayModeDesc@@V?$allocator@VCDisplayModeDesc@@@std@@@std@@XZ
#include "fable_string.h"
#include "fable_user_profile.h"
inline const std::vector<CDisplayModeDesc>& CUserProfileManager::GetDisplayModes() const { return DisplayModes; }
template <class T, T F> struct AddressOfFunction { static T Get() { return F; } };
typedef const std::vector<CDisplayModeDesc>& (CUserProfileManager::*GetDisplayModesFunction)() const;
GetDisplayModesFunction KeepGetDisplayModes() { return &CUserProfileManager::GetDisplayModes; }
''')
ed('006b6560',('struct CThemeChannel {','class CIDrawEnvironmentParams { public:\nstruct CThemeChannel {'),('fill<CThemeChannel*, CThemeChannel>(CThemeChannel*, CThemeChannel*, const CThemeChannel&)','fill<CIDrawEnvironmentParams::CThemeChannel*, CIDrawEnvironmentParams::CThemeChannel>(CIDrawEnvironmentParams::CThemeChannel*, CIDrawEnvironmentParams::CThemeChannel*, const CIDrawEnvironmentParams::CThemeChannel&)'))
q=glob.glob(D+'rebuild/src/compiled/00/6b/*_006b6560.cpp')[0]; t=open(q).read(); i=t.index('struct CThemeChannel {'); j=t.index('\n};',i)+3; open(q,'w').write(t[:j]+'\n};'+t[j:])
ed('0070c0d0',('GetMeshBank_2()','GetMeshBank() const',1),('    CMeshDataBank* GetMeshBank','    const CMeshDataBank& GetMeshBank'),('CMeshDataBank* CAnimateThing','const CMeshDataBank& CAnimateThing'),('return CMainGameComponent','return *CMainGameComponent'))
ed('00698b20',('    void PlayCameraSound(const CCharString& sound);','    void PlayCameraSoundThroughObservedThing(const CCharString& sound) const;'),('CGameCameraManager::PlayCameraSound(const CCharString& sound)','CGameCameraManager::PlayCameraSoundThroughObservedThing(const CCharString& sound) const'))
ed('00c2d0c0',whole='// Leaf: ??0CAtmosLimits@@QAE@JJ@Z\nclass CAtmosLimits { public: long First; long Second; CAtmosLimits(long a, long b); };\nCAtmosLimits::CAtmosLimits(long a, long b) { First = a; Second = b; }\n')
open(D+'rows','w').write('\n'.join(R)+'\n'); print(len(R),'rows')
