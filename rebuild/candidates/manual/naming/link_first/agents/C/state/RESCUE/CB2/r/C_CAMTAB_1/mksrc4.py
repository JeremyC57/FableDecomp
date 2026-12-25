# mksrc4.py : callers that write a class table (local class models replaced by the shared headers)
import re,sys
exec(open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_CAMTAB_1/mksrc2.py').read().split("CT='CGame")[0])
D='''#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CAIGAMECAMERABASE
#define FABLE_RETAIL_CGAMECAMERAMANAGER
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_NCAMERAMODES_CSCRIPTMODULE_CONSTRUCTORS
%s#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/CThing.h"
#include "engine/CWorld.h"
#include "engine/CAIGameCameraBase.h"
#include "engine/CGameCameraManager.h"
#include "engine/CCountedPointer.h"
#include "engine/NCameraModes_CScriptModule%s.h"
#include "engine/CGameScriptInterface.h"
#include "engine/CScriptThing.h"
'''
J='#define FABLE_RETAIL_CCOUNTEDPOINTER\n#define FABLE_RETAIL_JACKDRAGON_HOT_CTORS_PASS27\n'
B['00892b50']='\n'.join(head('00892b50'))+'\n'+D%(J,'DollyThing')+'''
void CGameScriptInterface::CameraCircleAroundThing(const CScriptThing& thing, const C3DVector& offset, float timeFor360Turn) const
{
    CGameCameraManager* manager;
    World->GetGameCamera()->GetCameraManager(&manager);
    manager->SetScriptedCameraMode(CCountedPointer<NCameraModes::CScriptModuleBase>(
        new NCameraModes::CScriptModuleDollyThing(thing.GetPThing(), offset, timeFor360Turn)));
}
'''
B['00892c20']='\n'.join(head('00892c20'))+'\n'+D%(J,'Dolly')+'''
void CGameScriptInterface::CameraCircleAroundPos(const C3DVector& pos, const C3DVector& offset, float timeFor360Turn) const
{
    CGameCameraManager* manager;
    World->GetGameCamera()->GetCameraManager(&manager);
    manager->SetScriptedCameraMode(CCountedPointer<NCameraModes::CScriptModuleBase>(
        new NCameraModes::CScriptModuleDolly(pos, offset, timeFor360Turn)));
}
'''

# 00715a70: only the local camera classes are replaced
t=open(C+'00715a70.head.cpp',encoding='latin-1').read()
i=t.index('namespace NCameraModes {  '); j=t.index('namespace NTCScriptedControl {'); t=t[:i]+t[j:]
a='#include "engine/GFFloatToLongNear.h"\n'; assert t.count(a)==1
t=t.replace(a,a+'#include "engine/NCameraModes_CScriptModuleGoToLookAt.h"\n#include "engine/NCameraModes_CScriptModuleFullTransition.h"\n')
a='#define FABLE_RETAIL_CCOUNTEDPOINTER\n'; assert t.count(a)==1
t=t.replace(a,a+'#define FABLE_RETAIL_NCAMERAMODES_CSCRIPTMODULE_CONSTRUCTORS\n')
a='    module->CutOutOverride = 1;\n    module->FOVOverride = 0.2f;\n'; assert t.count(a)==1
t=t.replace(a,'    module->SetCutOutOverride(true);\n    module->SetFOVOverride(0.2f);\n')
B['00715a70']=t
# 00699b00: the complete manager, camera, mode and script-control headers
h=[l for l in head('00699b00')]
B['00699b00']='\n'.join(h)+"""
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CAIGAMECAMERABASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CCAMERA_CTORS
#define FABLE_RETAIL_CGAMEPLAYERINTERFACE_CTOR
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_CTOR
#define FABLE_RETAIL_CGAMECAMERAMANAGER_FULL
#define FABLE_RETAIL_NCAMERAMODES_MODE_VIRTUAL_MODEL
#define FABLE_RETAIL_CGAMECAMERAMANAGER_SCRIPTEDCONTROL
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER
#define FABLE_RETAIL_CDISPLAYENGINE_GET3DENGINE
#define FABLE_RETAIL_CIENGINE
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_DISPLAYENGINE
#include "fable_string.h"
#include "engine/CGameCameraManager.h"
#include "engine/NCameraModes_CBase.h"
#include "engine/NCameraModes_CScriptedControl.h"
#include "engine/CDisplayEngine.h"
#include "engine/CIEngine.h"
#include "engine/CMainGameComponent.h"

namespace { extern CDefPointer<const CCameraModeDef> DEFAULT_CAMERA_MODE_DEF; }   // 0x013BA8D8

// The constructor (0x0069DFE0) is written here: FableWin.pdb has it in game_camera_manager.obj, the object of this function.
NCameraModes::CScriptedControl::CScriptedControl(CGameCameraManager& cam_man, const CDefPointer<const CCameraModeDef>& cam_mode_def,
                                                 CCountedPointer<CScriptModuleBase>& pbase)
    : CBase(cam_man, cam_mode_def), PScriptModule(pbase), ObservedThingMeshHeightOnInit(1.0f)
{
}

void CGameCameraManager::PreloadScriptedCamera(CCountedPointer<NCameraModes::CScriptModuleBase> module)
{
    CCamera savedCamera(Camera);
    CCamera savedOldCamera(OldCamera);
    CCountedPointer<NCameraModes::CBase> mode;
    mode.Reset(new NCameraModes::CScriptedControl(*this, DEFAULT_CAMERA_MODE_DEF, module));
    if (CurrentMode.Get())
        mode->TransferPersistantBaseData(*CurrentMode);
    mode->Init();
    CMainGameComponent::Get()->GetDisplayEngine().Get3DEngine().CutsceneAddCameraAngle(Camera);
    Camera = savedCamera;
    OldCamera = savedOldCamera;
}
"""

# 00636e90: the camera classes and the world come from the shared headers
t=open(C+'00636e90.head.cpp',encoding='latin-1').read()
i=t.index('class CGameCameraManager;\nnamespace NCameraModes {'); j=t.index('void CPlayer::InitModeViewHero'); t=t[:i]+"""#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER
#define FABLE_RETAIL_NCAMERAMODES_MODE_VIRTUAL_MODEL
#include "engine/CWorld.h"
#include "engine/CAIGameCameraBase.h"
#include "engine/CGameCameraManager.h"
#include "engine/NCameraModes_CMoveOnCylinder.h"

"""+t[j:]
a='((CWorld*)World)->CameraSource->GetCameraManager(&camera);'; assert t.count(a)==1
t=t.replace(a,'World->GetGameCamera()->GetCameraManager(&camera);')
a='new NCameraModes::CMoveOnCylinder(camera, def)'; assert t.count(a)==1
t=t.replace(a,'new NCameraModes::CMoveOnCylinder(*camera, def)')
a='#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER\n'; assert t.count(a)==1
t=t.replace(a,a+'#define FABLE_RETAIL_CWORLD\n#define FABLE_RETAIL_CAIGAMECAMERABASE\n#define FABLE_RETAIL_CINTELLIGENTPOINTER\n#define FABLE_RETAIL_C2DVECTOR\n#define FABLE_RETAIL_CCAMERA_CTORS\n#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_CTOR\n#define FABLE_RETAIL_CGAMECAMERAMANAGER_FULL\n#define FABLE_RETAIL_CGAMECAMERAMANAGER_PUSHCAMERAMODE\n')
B['00636e90']=t
for a,t in B.items(): open(C+'e/%s.cpp'%a,'w',encoding='latin-1').write(t)
print(' '.join(B))
