#define FABLE_RETAIL_C3DVECTOR_CROSS_XYZ_GROUP
// Leaf: ?SetPositionMatrix@C3DMeshObject@@QAEXABVC3DVector@@ABVCRightHandedSet@@M@Z
#define FABLE_RETAIL_C3DMESHOBJECT_SETPOSITIONMATRIX_PASS32
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_GETRIGHT_OUTOFLINE
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CMATRIX3X4_SETIDENTITY
#include "engine/CRightHandedSet.h"
#include "engine/C3DMeshObject.h"

void C3DMeshObject::SetPositionMatrix(const C3DVector& position,const CRightHandedSet& axes,float scale)
{
    const C3DVector up=axes.GetUp();
    const C3DVector forward=axes.GetForward();
    const C3DVector& right=axes.GetForward() ^ axes.GetUp();
    PositionMatrix.SetIdentity();
    PositionMatrix.PostTranslate(C3DVector(position.X,position.Y,position.Z));
    PositionMatrix.E11=-right.X;
    PositionMatrix.E12=-right.Y;
    PositionMatrix.E13=-right.Z;
    PositionMatrix.E21=-forward.X;
    PositionMatrix.E22=-forward.Y;
    PositionMatrix.E23=-forward.Z;
    PositionMatrix.E31=up.X;
    PositionMatrix.E32=up.Y;
    PositionMatrix.E33=up.Z;
    PositionMatrix.PreScale(scale);
}
