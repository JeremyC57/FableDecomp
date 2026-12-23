// CEngineInternalPrimitive2DAnimatedMesh::IsInsideFrustum(const CEngineCamera&, bool) -- a 2D mesh is never culled: always true
// Leaf: ?IsInsideFrustum@CEngineInternalPrimitive2DAnimatedMesh@@UAE_NABVCEngineCamera@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BCEA40.
// Identity: slot 20 of CEngineInternalPrimitive2DAnimatedMesh's vftable 0x012A7A44, inherited by its derived classes' tables; the spelling is in Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVE2DANIMATEDMESH
#include "engine/CEngineInternalPrimitive2DAnimatedMesh.h"
bool CEngineInternalPrimitive2DAnimatedMesh::IsInsideFrustum(const CEngineCamera&, bool)
{
    return true;
}
