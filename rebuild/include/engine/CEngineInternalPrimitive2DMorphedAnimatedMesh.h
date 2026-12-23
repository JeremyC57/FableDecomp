// Complete class (bases, virtual functions in slot order, access and signatures from both PDBs; slot addresses from the retail table); off by default.
#ifdef FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVE2DMORPHEDANIMATEDMESH
#ifndef FABLE_ENGINE_CENGINEINTERNALPRIMITIVE2DMORPHEDANIMATEDMESH_H
#define FABLE_ENGINE_CENGINEINTERNALPRIMITIVE2DMORPHEDANIMATEDMESH_H
#include "rebuild_abi.h"
class CEnginePrimitive;
#ifndef FABLE_RETAIL_PASS22_STATIC_MESH_RENDER
#define FABLE_RETAIL_PASS22_STATIC_MESH_RENDER
#endif
#ifndef FABLE_RETAIL_ENGINE_MORPH_INFO_DESTRUCTION
#define FABLE_RETAIL_ENGINE_MORPH_INFO_DESTRUCTION
#endif
#ifndef FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVE2DANIMATEDMESH
#define FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVE2DANIMATEDMESH
#endif
#include "engine/CEngineInternalPrimitive2DAnimatedMesh.h"
#include "engine/CEngineInternalPrimitiveMorphInfo.h"
class CEngineInternalPrimitive2DMorphedAnimatedMesh : public CEngineInternalPrimitive2DAnimatedMesh {
public:
#ifdef FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_CTORS
    // Opt-in (rows 0x00BD9710, 0x00BD6B90): FableWin.pdb ??0CEngineInternalPrimitive2DMorphedAnimatedMesh@@QAE@XZ (one PDB).
    CEngineInternalPrimitive2DMorphedAnimatedMesh();                    // 0x00BD9710
#endif
    virtual void Update(const CEnginePrimitive&, unsigned long);                                                             // slot 5 0x00BD2D50
    virtual CEngineInternalPrimitiveMorphInfo* GetMorphInfo();                                                               // slot 32 0x00BD9820
    // the destructor is implicit (compiler-made in the PDBs)
    CEngineInternalPrimitiveMorphInfo Morph;
};
#endif
#endif
#ifndef FABLE_ENGINE_CENGINEINTERNALPRIMITIVE2DMORPHEDANIMATEDMESH_H
#define FABLE_ENGINE_CENGINEINTERNALPRIMITIVE2DMORPHEDANIMATEDMESH_H
#ifdef FABLE_RETAIL_PASS22_ANIMATED_MESH_RENDER
// Layout: original PDB bases/fields and native00BD71B0 operands; no synthetic members.
#include "engine/CEngineInternalPrimitive2DAnimatedMesh.h"
#include "engine/CEngineInternalPrimitiveMorphInfo.h"
class CEngineInternalPrimitive2DMorphedAnimatedMesh:public CEngineInternalPrimitive2DAnimatedMesh {
public: CEngineInternalPrimitiveMorphInfo Morph;
};
FABLE_STATIC_ASSERT_AT(10, sizeof(CEngineInternalPrimitive2DMorphedAnimatedMesh)==0x188);
#else
// New header (wfA6b, row 0x00BD5C90 CEnginePrimitiveManagerAnimatedMeshesBase::RenderPrimitiveToShadowBuffer). FableWin.pdb
// ?GetMorphInfo@CEngineInternalPrimitive2DMorphedAnimatedMesh@@UAEPAVCEngineInternalPrimitiveMorphInfo@@XZ (virtual);
// CEngineInternalPrimitive2DMorphedAnimatedMesh : CEngineInternalPrimitive2DAnimatedMesh with Morph right after the retail-sized
// base (+0x150: the row reads +0x174 and takes +0x160, 0x00BD5F99..0x00BD5FD3). Needs FABLE_RETAIL_CENGINEINTERNALPRIMITIVE2DANIMATEDMESH.
#include "engine/CEngineInternalPrimitive2DAnimatedMesh.h"
#include "engine/CEngineInternalPrimitiveMorphInfo.h"
class CEngineInternalPrimitive2DMorphedAnimatedMesh : public CEngineInternalPrimitive2DAnimatedMesh {
public:
    virtual CEngineInternalPrimitiveMorphInfo* GetMorphInfo();
    CEngineInternalPrimitiveMorphInfo Morph;                             // +0x150
};
#endif
#endif
