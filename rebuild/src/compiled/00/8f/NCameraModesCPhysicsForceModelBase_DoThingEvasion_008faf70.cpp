// Leaf: ?DoThingEvasion@CPhysicsForceModelBase@NCameraModes@@UAE?AVC3DVector@@XZ
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS
#define FABLE_RETAIL_STLP_REMOVE_COPY_IF
#define FABLE_RETAIL_STLP_NOT1
#define FABLE_RETAIL_STLP_BACK_INSERTER
#define FABLE_RETAIL_STLP_LIST_REMOVE_IF_OUTOFLINE
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER
#define FABLE_RETAIL_NCAMERAMODES_CBASE_GETPOSITION_INLINE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CGAMECAMERAMANAGER_WORLD
#define FABLE_RETAIL_CGAMECAMERAMANAGER_CAMTOOLS_TYPED
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_STANDARDTHINGS
#define FABLE_RETAIL_CPHYSICSCOLLISIONPOINTSOBJECT_POINTS
#define FABLE_RETAIL_CPHYSICSFORCEMODELBASE_MESH_CALLER_PASS30
#define FABLE_RETAIL_CPHYSICSFORCEMODELBASE_UNITSET_ANONYMOUS
#include "engine/NCameraModes_CPhysicsForceModelBase.h"

namespace NCameraModes {
C3DVector CPhysicsForceModelBase::DoThingEvasion()
{
    C3DVector position = GetPosition();
    std::list<const CThing*> things;
    GetCameraManager().GetCameraTools().GetStandardThings(things, position, 50.0f);
    things.remove_if(std::not1(CGetThingsWithCollisionMesh()));
    std::list<CPhysicsMeshObject> meshes;
    std::transform(things.begin(), things.end(), std::back_inserter(meshes), CGetMeshObject());
    UpdateScan(Things, meshes, position, 1, 50.0f);
    Things.GetPointsList();
    float potential[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    for (std::list<C3DVector>::iterator it = Things.Points.begin(); it != Things.Points.end(); ++it) {
        for (long i = 0; i < 4; ++i) {
            C3DVector sample = UnitSet[i] * 0.1f + position;
            potential[i] += 5.0f / (sample - *it).GetMagnitude();
        }
    }
    float gradient[3] = { (potential[1] - potential[0]) * 10.0f, (potential[2] - potential[0]) * 10.0f, (potential[3] - potential[0]) * 10.0f };
    return C3DVector(gradient[0], gradient[1], gradient[2]);
}
}
