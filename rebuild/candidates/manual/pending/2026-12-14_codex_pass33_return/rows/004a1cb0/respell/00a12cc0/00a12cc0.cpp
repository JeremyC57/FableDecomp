#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
// Flags: /O2 /Oy /W3
// Leaf: ??0CPhysicsMeshObject@@QAE@ABV?$CIVCountedPointer@$$CBVCPhysicsMesh@@@@ABVC3DVector@@ABVCRightHandedSet@@M@Z
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CPHYSICSMESHOBJECT
#define FABLE_RETAIL_MESH_OBJECT_POSITION_CTOR_PASS31
#define FABLE_RETAIL_CPHYSICSMESHOBJECT_SETPOSITIONMATRIX
#include "engine/CPhysicsMesh.h"
#include "engine/CPhysicsMeshObject.h"
CPhysicsMeshObject::CPhysicsMeshObject(const CIVCountedPointer<const CPhysicsMesh>& mesh,
                                       const C3DVector& position,const CRightHandedSet& axes,float scale)
{
    Mesh = mesh;
    SetPositionMatrix(position, axes, scale);
}
