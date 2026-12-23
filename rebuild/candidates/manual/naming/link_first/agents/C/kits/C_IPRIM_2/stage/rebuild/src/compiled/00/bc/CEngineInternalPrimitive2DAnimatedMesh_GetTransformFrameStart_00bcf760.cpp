// CEngineInternalPrimitive2DAnimatedMesh::GetTransformFrameStart(CMatrix3x4& transform) const -- the object matrix at the start of the frame: the start orientation re-orthogonalised and normalised, CalcObjectMatrix at the start position with a hundredth of the mesh's bounding radius as scale, then turned a quarter about X; always true
// Leaf: ?GetTransformFrameStart@CEngineInternalPrimitive2DAnimatedMesh@@UBE_NAAVCMatrix3x4@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BCF760, 464 bytes, `ret 4`.
// Identity: slot 30 of CEngineInternalPrimitive2DAnimatedMesh's vftable 0x012A7A44, inherited by CEngineInternalPrimitive2DMorphedAnimatedMesh's; the spelling is in Ego_r.pdb and FableWin.pdb.
// Callees: CRightHandedSet::MakePerpendicular 0x00A22E10, C3DVector::AccurateNormalise 0x00A14440 (x2, from the inlined Normalise), CalcObjectMatrix 0x00BEBAA0.
// Constants: 0.01f 0x01230A5C, 0.0f 0x0122DEDC, 1.0f 0x0122DED8.
// Shape: the orientation copy is a frame local in its own `{}` scope, so the `rep movsd` copy of the matrix taken by the
//   inlined rotation reuses its words. The rotation multiplies every row (translation included, no translation term) by a
//   constant 3x3 built from literals: VC7.1 propagates the constants, folds the `* 1.0f` terms, keeps the `* 0.0f` products
//   (CSE'd across a row, one spilled to the dead argument slot) and turns `+ y * -1.0f` into `- y * 1.0f`.
#define FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVE2DANIMATEDMESH
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_NORMALISE
#define FABLE_RETAIL_C3DBOUNDINGSPHERE
#define FABLE_RETAIL_CMESHDATABANK_BASES
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_CMESHDATABANKENTRY
#define FABLE_RETAIL_C3DMESHINFO_BOUNDINGBOX
#define FABLE_RETAIL_C3DMESHINFO_BOUNDINGSPHERE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_WORLDPOS
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_ORIGINAL_CACHE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEMESHBASE_CALCOBJECTMATRIX
#include "fable_compiler.h"
#include "engine/CRightHandedSet.h"
#include "engine/CMatrix3x4.h"
#include "engine/CEngineInternalPrimitive2DAnimatedMesh.h"
#include "engine/C3DMeshInfo.h"

struct CMatrix3x3 {
    float E11, E12, E13;
    float E21, E22, E23;
    float E31, E32, E33;
    CMatrix3x3(float a, float b, float c, float d, float e, float f, float g, float h, float i)
        : E11(a), E12(b), E13(c), E21(d), E22(e), E23(f), E31(g), E32(h), E33(i) {}
};
FABLE_FORCEINLINE void Rotate(CMatrix3x4& m, const CMatrix3x3& b)
{
    CMatrix3x4 a(m);
    m.E11 = a.E11 * b.E11 + a.E12 * b.E21 + a.E13 * b.E31;
    m.E12 = a.E11 * b.E12 + a.E12 * b.E22 + a.E13 * b.E32;
    m.E13 = a.E11 * b.E13 + a.E12 * b.E23 + a.E13 * b.E33;
    m.E21 = a.E21 * b.E11 + a.E22 * b.E21 + a.E23 * b.E31;
    m.E22 = a.E21 * b.E12 + a.E22 * b.E22 + a.E23 * b.E32;
    m.E23 = a.E21 * b.E13 + a.E22 * b.E23 + a.E23 * b.E33;
    m.E31 = a.E31 * b.E11 + a.E32 * b.E21 + a.E33 * b.E31;
    m.E32 = a.E31 * b.E12 + a.E32 * b.E22 + a.E33 * b.E32;
    m.E33 = a.E31 * b.E13 + a.E32 * b.E23 + a.E33 * b.E33;
    m.E41 = a.E41 * b.E11 + a.E42 * b.E21 + a.E43 * b.E31;
    m.E42 = a.E41 * b.E12 + a.E42 * b.E22 + a.E43 * b.E32;
    m.E43 = a.E41 * b.E13 + a.E42 * b.E23 + a.E43 * b.E33;
}
bool CEngineInternalPrimitive2DAnimatedMesh::GetTransformFrameStart(CMatrix3x4& transform) const
{
    {
        CRightHandedSet orientation(Orientation.StartOrientation);
        orientation.MakePerpendicular();
        orientation.Normalise();
        CalcObjectMatrix(transform, WorldPos.StartPosition, orientation, MeshInfo->GetBoundingSphere().GetRadius() * 0.01f);
    }
    Rotate(transform, CMatrix3x3(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 1.0f, 0.0f));
    return true;
}
