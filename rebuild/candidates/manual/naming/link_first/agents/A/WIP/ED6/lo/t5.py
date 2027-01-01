"""t5.py : trial texts w/lt5: one shared body each for 00406880, 00698b20, 0070c0d0; the constants as literals. Variants of 00b314e0 in w/lt5b"""
import os,re
src_=open(os.environ['S']+'/keep/ED6/lo/t2.py').read(); exec(src_[:src_.index("put('00406880'")].replace('w/lt2/','w/lt5/'))
E=D+'rebuild/include/engine/'; os.makedirs(E,exist_ok=True)
open(E+'CUserProfileManager_GetDisplayModes.h','w').write('''#ifndef FABLE_ENGINE_CUSERPROFILEMANAGER_GETDISPLAYMODES_H
#define FABLE_ENGINE_CUSERPROFILEMANAGER_GETDISPLAYMODES_H
// The one body of ?GetDisplayModes@CUserProfileManager@@QBE.. 0x00406880 (class: fable_user_profile.h), for its row and the rows of the same source file that hold it in place.
#include "fable_user_profile.h"
inline const std::vector<CDisplayModeDesc>& CUserProfileManager::GetDisplayModes() const
{
    return DisplayModes;
}
#endif
''')
keep='''typedef const std::vector<CDisplayModeDesc>& (CUserProfileManager::*GetDisplayModesFunction)() const;
GetDisplayModesFunction KeepGetDisplayModes() { return &CUserProfileManager::GetDisplayModes; }
'''
put('00406880','// Leaf: ?GetDisplayModes@CUserProfileManager@@QBEABV?$vector@VCDisplayModeDesc@@V?$allocator@VCDisplayModeDesc@@@std@@@std@@XZ\n'+'\n'.join(l for l in rt('004093e0').split('\n') if re.match(r'#(define|include)|class \w+;$',l))+'\n#include "engine/CUserProfileManager_GetDisplayModes.h"\n'+keep)
B='const std::vector<CDisplayModeDesc>& CUserProfileManager::GetDisplayModes() const\n{\n    return DisplayModes;\n}\n'
for a in('004093e0','00409b70','0040a7f0','0040c790'): put(a,rep(rt(a),(B,'#include "engine/CUserProfileManager_GetDisplayModes.h"\n')))
I=W+'rebuild/include/engine/CGameCameraManager.h'; h=open(I,encoding='latin1',newline='').read(); nl='\r\n' if '\r\n' in h else '\n'; h=h.replace('\r\n','\n')
x='#ifdef FABLE_RETAIL_CGAMECAMERAMANAGER_PUSHZTARGETMODE\n'; assert h.count(x)==1
h=h.replace(x,'''#ifdef FABLE_RETAIL_CGAMECAMERAMANAGER_OBSERVEDTHINGSOUND
public:
    void PlayCameraSoundThroughObservedThing(const CCharString& name) const;                  // 0x00698B20
    void PushUpManualCameraList();                                                            // 0x00698B50
private:
#endif
'''+x); open(E+'CGameCameraManager.h','w',encoding='latin1',newline='').write(h.replace('\n',nl))
open(E+'CGameCameraManager_PlayCameraSound.h','w').write('''#ifndef FABLE_ENGINE_CGAMECAMERAMANAGER_PLAYCAMERASOUND_H
#define FABLE_ENGINE_CGAMECAMERAMANAGER_PLAYCAMERASOUND_H
#include "engine/CThingGameObject.h"
#include "engine/CGameCameraManager.h"
namespace { void __fastcall PlayCameraSoundThroughObservedThing(const CThing* thing, const CCameraManagerDef& def, const CCharString& sound); }   // 0x00698A30
inline void CGameCameraManager::PlayCameraSoundThroughObservedThing(const CCharString& name) const   // 0x00698B20
{
    ::PlayCameraSoundThroughObservedThing(PObservedThing.Get(), *PDef, name);
}
#endif
''')
pre='\n'.join(l for l in rt('00698e40').split('\n') if re.match(r'#(define|include)|class \w+;$',l))+'\n'
pre=pre.replace('#include "fable_string.h"\n','#define FABLE_RETAIL_CGAMECAMERAMANAGER_OBSERVEDTHINGSOUND\n#include "fable_string.h"\n',1)+'#include "engine/CGameCameraManager_PlayCameraSound.h"\n'
put('00698b20','// Leaf: ?PlayCameraSoundThroughObservedThing@CGameCameraManager@@QBEXABVCCharString@@@Z\n'+pre+'typedef void (CGameCameraManager::*SoundFunction)(const CCharString&) const;\nSoundFunction KeepSound() { return &CGameCameraManager::PlayCameraSoundThroughObservedThing; }\n')
put('00698b50',pre+'''void CGameCameraManager::PushUpManualCameraList()
{
    BlockModeChange = false;
    UsingCameraManually = true;
    if (PObservedThing.Get() && !PObservedThing->IsDead()) {
        if (!PPendingScriptModule.Get()) {
            if (!PCurrentScriptModule.Get() || PCurrentScriptModule->IsFinished()) {
                std::vector<CDefPointer<const CCameraModeDef> >::iterator const& first = CameraList.begin();
                if (CameraListIndex == first) {
                    CCharString sound("CAMERA_LIST_PUSH_ERROR");
                    PlayCameraSoundThroughObservedThing(sound);
                } else {
                    --CameraListIndex;
                    PreparePendingMode(*CameraListIndex);
                    CCharString sound("CAMERA_LIST_PUSH_UP");
                    PlayCameraSoundThroughObservedThing(sound);
                }
            }
        }
    }
}
''')
t=rt('0070d940'); d='\n'.join(l for l in t.split('\n') if re.match(r'#define FABLE_RETAIL|#include|class \w+;$',l))+'\n'
put('0070c0d0','// Leaf: ?GetMeshBank@CAnimateThing@@QBEABVCMeshDataBank@@XZ\n'+d+'typedef const CMeshDataBank& (CAnimateThing::*MeshBankFunction)() const;\nMeshBankFunction KeepGetMeshBank() { return &CAnimateThing::GetMeshBank; }\n')
put('00829d20',re.sub(r'extern const float g_miniMapEdge[YZ];.*\n','',rt('00829d20')).replace('g_miniMapEdgeZ','51.0f').replace('g_miniMapEdgeY','4740.0f'))
put('005beb57',re.sub(r'extern const float g_mapEdgeZ;.*\n','',rt('005beb57')).replace('> g_mapEdgeZ','> 51.0f'))
L=lambda t: re.sub(r'static const float k\w+ = .*\n','',t).replace('kPi','3.14159265f').replace('kTwoPi','6.28318531f').replace('kMinusPi','-3.14159265f')
put('00c25f40',re.sub(r'static const float k\w+ = .*\n','',rt('00c25f40')).replace('kTwoPi','6.28318531f').replace('kMinusPi','-3.14159265f').replace('kPi','3.14159265f'))
for a in('00c2d160','00c2d210'): put(a,re.sub(r' +static const float k\w+;.*\n','',rt(a)).replace('kTwoPi','6.28318531f').replace('kMinusPi','-3.14159265f').replace('kPi','3.14159265f'))
b=re.sub(r'extern const float g_(DegreesPerTurn|TurnsPerDegree|TwoPi);.*\n','',rt('00b314e0')); i=b.index('class C2DBoxF')
F='''inline float TurnsToDegrees(float turns) { return turns * 360.0f; }
inline float DegreesToRadians(float degrees) { return degrees * (1.0f / 360.0f) * 6.28318531f; }
'''
b=b[:i]+F+b[i:]; b=re.sub(r'(GameCamera->Get\w+FOV\(\)) \* g_TwoPi \* g_TurnsPerDegree \* g_DegreesPerTurn',r'DegreesToRadians(TurnsToDegrees(\1))',b); put('00b314e0',b)
open(D+'rows','w').write('\n'.join(R)+'\n')
