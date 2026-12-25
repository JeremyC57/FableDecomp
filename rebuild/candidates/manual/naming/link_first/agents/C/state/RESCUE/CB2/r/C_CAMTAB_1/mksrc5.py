# mksrc5.py : homes of table slots that carry a stand-in name or access; local class models replaced by the shared headers
import re
exec(open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_CAMTAB_1/mksrc2.py').read().split("CT='CGame")[0])
def put(a,leaf,text):
    h=head(a); n=[i for i,l in enumerate(h) if l.startswith('// Leaf:')]
    if n: h[n[0]]='// Leaf: '+leaf
    else: h.insert(1,'// Leaf: '+leaf)
    B[a]='\n'.join(h)+'\n'+text
N='@NCameraModes@@'
put('005ed0e0','?IsFinished@CScriptModuleBase'+N+'UBE_NXZ','''#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/NCameraModes_CScriptModuleBase.h"

bool NCameraModes::CScriptModuleBase::IsFinished() const
{
    return false;
}
''')
SP='#define FABLE_RETAIL_CINTELLIGENTPOINTER\n#define FABLE_RETAIL_NCAMERAMODES_CSCRIPTMODULESPLINE\n'
put('008543b0','?GetModuleFOV@CScriptModuleSpline'+N+'UBE_NAAM@Z',SP+'''#include "engine/NCameraModes_CScriptModuleBase.h"

bool NCameraModes::CScriptModuleSpline::GetModuleFOV(float& fov) const
{
    fov = CurrentSplineFOV;
    return true;
}
''')
put('00853260','?IsFinished@CScriptModuleSpline'+N+'UBE_NXZ',SP+'''#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_SCRIPT_MODULE_SPLINE_UPDATE
#include "engine/CThing.h"
#include "engine/NCameraModes_CScriptModuleBase.h"

bool NCameraModes::CScriptModuleSpline::IsFinished() const
{
    const CThing* camera_point = GetPCameraPoint();
    if (camera_point == 0)
        return true;
    if (camera_point->IsDead())
        return true;
    return ReallyFinished ? true : false;
}
''')
put('0069e060','?GetObservedThingCurrentMeshHeight@CScriptedControl'+N+'UBEMXZ','''#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER
#define FABLE_RETAIL_NCAMERAMODES_MODE_VIRTUAL_MODEL
#define FABLE_RETAIL_CGAMEPLAYERINTERFACE_CTOR
#include "engine/NCameraModes_CScriptedControl.h"

float NCameraModes::CScriptedControl::GetObservedThingCurrentMeshHeight() const
{
    return ObservedThingMeshHeightOnInit;
}
''')
put('00853580','?Update@CScriptModuleTransitionBetweenPoints'+N+'UAEXXZ','''#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_CAMERAFOCALPOS
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER
#define FABLE_RETAIL_NCAMERAMODES_CBASE_GETPOSITION_INLINE
#define FABLE_RETAIL_NCAMERAMODES_CBASE_SETPOSITION_INLINE
#define FABLE_RETAIL_PROJECTILE_SETFOV_PASS28
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/ThingAlive.h"
#include "engine/CWorld.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/NCameraModes_CBase.h"
#include "engine/NCameraModes_CScriptModuleTransitionBetweenPoints.h"

void NCameraModes::CScriptModuleTransitionBetweenPoints::Update()
{
    if (CWorld::GetFrame() < EndFrame) {
        GetOwner().SetPosition(GetOwner().GetPosition() + Increment);
        if (IS_THING_ALIVE(PThing)) {
            C3DVector focal = PThing.Get()->GetTCGraphicAppearance()->GetCameraFocalPos(1.0f);
            LookAtPos = focal;
        }
        else {
            LookAtPos.X = LookAtIncrement.X + LookAtPos.X;
            LookAtPos.Y = LookAtIncrement.Y + LookAtPos.Y;
            LookAtPos.Z = LookAtIncrement.Z + LookAtPos.Z;
        }
    }
    GetOwner().SetObservedPos(LookAtPos);
    GetOwner().SetFOV(FOV);
}
''')
for a,t in B.items(): open(C+'e/%s.cpp'%a,'w',encoding='latin-1').write(t)
print(' '.join(B))
