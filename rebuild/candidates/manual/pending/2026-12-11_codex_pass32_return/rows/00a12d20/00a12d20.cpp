// Leaf: ?GetNavigationLineList@CPhysicsMeshObject@@QBEXAAV?$vector@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@J@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CPHYSICSMESHOBJECT
#define FABLE_RETAIL_CPHYSICSMESHOBJECT_MATRIX
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CPHYSICSMESH_NAVIGATIONLINELEVELS
#define FABLE_RETAIL_CPHYSICSMESH_GET_NAVIGATION_LINES_PASS32
#define FABLE_RETAIL_NAVIGATION_MESH_HELPER_CALLERS_PASS31
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C2DVECTOR_FROM3D
#define FABLE_RETAIL_C2DLINEF_FROM3D
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CMATRIX3X4_TRANSFORMPOINT_LTR
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "engine/C2DLineF.h"
#include "engine/CPhysicsMesh.h"
#include "engine/CPhysicsMeshObject.h"

void CPhysicsMeshObject::GetNavigationLineList(std::vector<C2DLineF>& list, long level) const
{
    const CArray<C2DLineF>& lines = Mesh->GetNavigationLines(level);
    CArray<C2DLineF>::const_iterator it;
    for (it = lines.begin(); it != lines.end(); ++it) {
        const C2DLineF& line = *it;
        C3DVector start(line.Point1.X, line.Point1.Y, 0.0f);
        C3DVector end(line.Point2.X, line.Point2.Y, 0.0f);
        PositionMatrix.TransformPoint(start);
        PositionMatrix.TransformPoint(end);
        list.push_back(C2DLineF(start, end));
    }
}
