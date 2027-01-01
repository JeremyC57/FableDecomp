"""w12/d5.py : 0x008FAA80 DoCreatureEvasion on the shared classes"""
import sys; sys.path.insert(0,__file__.rsplit('/',1)[0]); from dlib import *
SW='''FABLE_RETAIL_C3DVECTOR FABLE_RETAIL_DEF_CLASS_BASE FABLE_RETAIL_STLP_LIST FABLE_RETAIL_STLP_LIST_BASE_DTOR_VISIBLE_NOINLINE FABLE_RETAIL_CCOUNTEDPOINTER FABLE_RETAIL_CTHING FABLE_RETAIL_CTCBASE FABLE_RETAIL_CTCGRAPHICAPPEARANCE_CAMERAFOCALPOS FABLE_RETAIL_CTHINGPHYSICAL
FABLE_RETAIL_CTHINGGAMEOBJECT FABLE_RETAIL_CINTELLIGENTPOINTER FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER FABLE_RETAIL_CWORLD FABLE_RETAIL_CGAMECAMERAMANAGER_WORLD FABLE_RETAIL_CPHYSICSCOLLISIONPOINTSOBJECT_POINTS FABLE_RETAIL_CPHYSICSFORCEMODELBASE_MESH_SCAN_DECL_PASS30 FABLE_RETAIL_CPHYSICSFORCEMODELBASE_UNITSET_ANONYMOUS'''.split()
out('008faa80','''// NCameraModes::CPhysicsForceModelBase::DoCreatureEvasion() -- the push away from the observed creature: its focal point at the height of the camera is a source of the potential, sampled at four points around the camera, and the gradient is returned
// Leaf: ?DoCreatureEvasion@CPhysicsForceModelBase@NCameraModes@@UAE?AVC3DVector@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008FAA80, 417 bytes, `ret 4` (C3DVector by hidden pointer).
// Name: Ego_r.pdb and FableWin.pdb, public and virtual.
// Callees: CBase::GetObservedThing 0x0084F1B0, CTCGraphicAppearance::GetCameraFocalPos 0x004C12D0, malloc 0x00BFEA0E (list header and node), ~_List_base<C3DVector> 0x0048CA60.
// Data: UnitSet 0x013893AC {0, X, Y, Z}. Constants: 0.1f 0x0122EE58, 50.0f 0x0124E7F8, 10.0f 0x01237F0C.
// Shape: the point in the list is C3DVector(focal.X, focal.Y, position.Z). ~_List_base has a visible body that is not expanded, so VC7.1 knows that the list header does not escape.
'''+''.join('#define %s\n'%x for x in SW)+'''#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingGameObject.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/NCameraModes_CBase.h"
#include "engine/NCameraModes_CPhysicsForceModelBase.h"

namespace NCameraModes {
C3DVector CPhysicsForceModelBase::DoCreatureEvasion()
{
    C3DVector focal = Owner.GetObservedThing()->GetTCGraphicAppearance()->GetCameraFocalPos(1.0f);
    C3DVector position = LinkedState.Position;
    std::list<C3DVector> creatures;
    creatures.push_back(C3DVector(focal.X, focal.Y, position.Z));
    float potential[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    for (std::list<C3DVector>::iterator it = creatures.begin(); it != creatures.end(); ++it) {
        for (long i = 0; i < 4; ++i) {
            C3DVector sample = UnitSet[i] * 0.1f + position;
            potential[i] += 50.0f / (sample - *it).GetMagnitude();
        }
    }
    return C3DVector((potential[1] - potential[0]) * 10.0f, (potential[2] - potential[0]) * 10.0f, (potential[3] - potential[0]) * 10.0f);
}
}
''')
