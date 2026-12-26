"""the rows at the same addresses that A's older claims or C hold"""
import os,sys,re; sys.path.insert(0,os.environ['L']+'/tools'); from edlib import *
R='004a6e30 0095b020 006e28a0 006e28d0 004bd2e0 004be170 004be2c0 006e71f0 006e7820 00cbfb7d'.split(); fresh(*R)
def sub(a,*S):
    t,n=rd(path(a))
    for x,y in S:
        t,k=re.subn(x,y,t,flags=re.M); assert k,(a,x)
    wr(path(a),t,n)
for a in ('004a6e30','0095b020'): sub(a,(r'^extern long g_NavigatorTypeHover;.*\n','extern const unsigned long NAVIGATOR_TYPE_FLYER;   // 0x0129CB44\n'),(r'\bg_NavigatorTypeHover\b','NAVIGATOR_TYPE_FLYER'))
for a in ('006e28a0','006e28d0'):
    sub(a,(r'^class CWorld \{ public:\n(?:.*\n)??\};\nextern CWorld\* g_pWorld;.*\n',''),(r'^class CMainGameComponent \{ public: long GetCurrentServerFrame\(\) const; \};\n','#define FABLE_RETAIL_CMAINGAMECOMPONENT\n#define FABLE_RETAIL_CMAINGAMECOMPONENT_SERVERFRAME_OUTOFLINE\n#include "engine/CMainGameComponent.h"        // PMainGameComponent 0x013B86A0\n'),(r'reinterpret_cast<const CMainGameComponent\*>\(g_pWorld\)->','CMainGameComponent::Get()->'))
D='#define FABLE_RETAIL_CDISPLAYENGINE_FADERANGERATIO\n#include "engine/CDisplayEngine.h"              // GetGamePrimitiveDefaultFadeRangeRatio() reads 0x013B8774\n'
sub('004bd2e0',(r'^extern float g_primitiveDrawDistanceScale;.*\n',D),(r'\bg_primitiveDrawDistanceScale\b','CDisplayEngine::GetGamePrimitiveDefaultFadeRangeRatio()'))
for a in ('004be170','004be2c0'): sub(a,(r'^extern CMeshDataBank\* g_pMeshDataBank;.*\n',''),(r'\bg_pMeshDataBank\b','PMeshBank'),(r'^class CTCGraphicAppearance \{ public:\n','class CTCGraphicAppearance {\nprotected:\n    static CMeshDataBank* PMeshBank;                        // 0x013B8A04\npublic:\n'))
P='#define FABLE_RETAIL_CASUSPENDABLEPROCESS_ACTIVE_PASS27   // GetPActiveProcess() reads PActiveProcess 0x013D2838\n'
for a in ('006e71f0','006e7820','00cbfb7d'):
    sub(a,(r'^extern CSuspendableProcessMicrothread\* g_pScriptRunner;.*\n',''),(r'^#include "engine/CSuspendableProcessMicrothread.h"',P+'#include "engine/CSuspendableProcessMicrothread.h"'))
    t,n=rd(path(a)); t=re.sub(r'^(?!//)(.*)$',lambda m:m[1].replace('g_pScriptRunner->StopRunning','CASuspendableProcess::GetPActiveProcess()->IsSuspendableProcessStopping()').replace('g_pScriptRunner','CASuspendableProcess::GetPActiveProcess()'),t,flags=re.M); t=re.sub(r'the established \?g_pScriptRunner@@3PAVCSuspendableProcessMicrothread@@A','CASuspendableProcess::PActiveProcess (Ego_r.pdb / FableWin.pdb)',t).replace('g_pScriptRunner','PActiveProcess'); wr(path(a),t,n)
