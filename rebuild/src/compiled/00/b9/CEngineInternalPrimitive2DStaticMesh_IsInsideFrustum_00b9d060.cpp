// CEngineInternalPrimitive2DStaticMesh::IsInsideFrustum(const CEngineCamera&, bool) -- a 2D mesh is never culled: always true
// Leaf: ?IsInsideFrustum@CEngineInternalPrimitive2DStaticMesh@@UAE_NABVCEngineCamera@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B9D060.
// Identity: slot 20 of CEngineInternalPrimitive2DStaticMesh's vftable 0x012A42E4 and of no other table; the spelling is in Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVE2DSTATICMESH
#include "engine/CEngineInternalPrimitive2DStaticMesh.h"
bool CEngineInternalPrimitive2DStaticMesh::IsInsideFrustum(const CEngineCamera&, bool)
{
    return true;
}
