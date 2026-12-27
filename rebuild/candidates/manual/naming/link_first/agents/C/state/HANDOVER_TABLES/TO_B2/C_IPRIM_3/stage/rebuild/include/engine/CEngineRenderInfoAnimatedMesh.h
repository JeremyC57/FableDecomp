#ifndef FABLE_ENGINE_CENGINERENDERINFOANIMATEDMESH_H
#define FABLE_ENGINE_CENGINERENDERINFOANIMATEDMESH_H
#include "engine/CEngineRenderInfoMeshBase.h"
#include "engine/CMatrix3x4.h"
class CMatrix4x4;
// Layout: both original PDBs size72; native SetupMesh2D RenderFrame+124 and BoneTransforms+120 from owner+e0.
class CEngineRenderInfoAnimatedMesh:public CEngineRenderInfoMeshBase {
#ifdef FABLE_RETAIL_CENGINERENDERINFOANIMATEDMESH_CTOR
public:
 // Opt-in (row 0x00BD92E0): the default constructor (FableWin.pdb only, one PDB), expanded in retail (0x00BD93A6: BoneTransforms 0, RenderFrame -1).
 CEngineRenderInfoAnimatedMesh():BoneTransforms(0),RenderFrame(-1){}
#endif
public:CMatrix3x4 ObjectTransform;float Distance;CMatrix4x4* BoneTransforms;long RenderFrame;
};
FABLE_STATIC_ASSERT_AT(10, sizeof(CEngineRenderInfoAnimatedMesh)==72);
#endif
