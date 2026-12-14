// Flags: /O2 /Oy /W3
// Leaf: ??0C3DMeshObject@@QAE@PBVC3DMeshInfo@@ABVC3DVector@@ABVCRightHandedSet@@M@Z
#define FABLE_RETAIL_C3DMESHOBJECT_RENDER_CONSTRUCTOR_PASS33
#define FABLE_RETAIL_C3DMESHOBJECT_INLINE
#define FABLE_RETAIL_C3DMESHOBJECT_SETPOSITIONMATRIX_PASS32
#define FABLE_RETAIL_C3D_MESH_OBJECT_SET_MESH_PASS33
#include "engine/CRightHandedSet.h"
#include "engine/C3DMeshObject.h"

C3DMeshObject::C3DMeshObject(const C3DMeshInfo* pMeshInfo, const C3DVector& position, const CRightHandedSet& orientation, float scale)
    : CBaseClass(), Mesh(), InversePositionMatrixSetup(false), Scale(scale)
{
    SetMesh(pMeshInfo);
    SetPositionMatrix(position, orientation, scale);
}

namespace {
template<class T> void destroy(T* object) { object->T::~T(); }
template void destroy<C3DMeshObject >(C3DMeshObject*);
}
