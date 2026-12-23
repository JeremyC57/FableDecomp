// Complete class (bases, virtual functions in slot order, access and signatures from both PDBs; slot addresses from the retail table); off by default.
#ifdef FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVEMORPHEDANIMATEDMESH
#ifndef FABLE_ENGINE_CENGINEINTERNALPRIMITIVEMORPHEDANIMATEDMESH_H
#define FABLE_ENGINE_CENGINEINTERNALPRIMITIVEMORPHEDANIMATEDMESH_H
#include "rebuild_abi.h"
class CEnginePrimitive;
#ifndef FABLE_RETAIL_PASS22_STATIC_MESH_RENDER
#define FABLE_RETAIL_PASS22_STATIC_MESH_RENDER
#endif
#ifndef FABLE_RETAIL_ENGINE_MORPH_INFO_DESTRUCTION
#define FABLE_RETAIL_ENGINE_MORPH_INFO_DESTRUCTION
#endif
// The base has to have retail's size (0x128), so that Morph stands at +0x128.
#ifndef FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_ORIGINAL_CACHE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_ORIGINAL_CACHE
#endif
#ifndef FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVEANIMATEDMESH
#define FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVEANIMATEDMESH
#endif
#include "engine/CEngineInternalPrimitiveAnimatedMesh.h"
#include "engine/CEngineInternalPrimitiveMorphInfo.h"
class CEngineInternalPrimitiveMorphedAnimatedMesh : public CEngineInternalPrimitiveAnimatedMesh {
public:
#ifdef FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_CTORS
    // Opt-in (rows 0x00BD9940, 0x00BD6DF0): FableWin.pdb ??0CEngineInternalPrimitiveMorphedAnimatedMesh@@QAE@XZ (one PDB).
    CEngineInternalPrimitiveMorphedAnimatedMesh();                      // 0x00BD9940
#endif
    virtual void Update(const CEnginePrimitive&, unsigned long);                                                             // slot 5 0x00BD2B70
    virtual CEngineInternalPrimitiveMorphInfo* GetMorphInfo();                                                               // slot 32 0x00BD9A30
    // the destructor is implicit (compiler-made in the PDBs)
    CEngineInternalPrimitiveMorphInfo Morph;
};
#endif
#endif
#ifndef FABLE_ENGINE_CENGINEINTERNALPRIMITIVEMORPHEDANIMATEDMESH_H
#define FABLE_ENGINE_CENGINEINTERNALPRIMITIVEMORPHEDANIMATEDMESH_H
#ifdef FABLE_RETAIL_PASS22_ANIMATED_MESH_RENDER
// Layout: original PDB bases/fields and native00BD71B0 operands; no synthetic members.
#include "engine/CEngineInternalPrimitiveAnimatedMesh.h"
#include "engine/CEngineInternalPrimitiveMorphInfo.h"
class CEngineInternalPrimitiveMorphedAnimatedMesh:public CEngineInternalPrimitiveAnimatedMesh {
public: CEngineInternalPrimitiveMorphInfo Morph;
};
FABLE_STATIC_ASSERT_AT(10, sizeof(CEngineInternalPrimitiveMorphedAnimatedMesh)==0x160);
#else
// New header (wfA6b, row 0x00BD5C90 CEnginePrimitiveManagerAnimatedMeshesBase::RenderPrimitiveToShadowBuffer). Ego_r.pdb / FableWin.pdb
// CEngineInternalPrimitiveMorphedAnimatedMesh : CEngineInternalPrimitiveAnimatedMesh with Morph (CEngineInternalPrimitiveMorphInfo) right
// after the retail-sized base (+0x128: the row reads the hidden-material names count at +0x14C and takes &Morph.CompositeSurfaces
// = +0x138, 0x00BD5F4C..0x00BD5F8C); ?GetMorphInfo@CEngineInternalPrimitiveMorphedAnimatedMesh@@UAEPAVCEngineInternalPrimitiveMorphInfo@@XZ
// (virtual). The morph-info class is engine/CEngineInternalPrimitiveMorphInfo.h. Needs the retail-sized base
// (FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_ORIGINAL_CACHE).
#include "engine/CEngineInternalPrimitiveAnimatedMesh.h"
#include "engine/CEngineInternalPrimitiveMorphInfo.h"
class CEngineInternalPrimitiveMorphedAnimatedMesh : public CEngineInternalPrimitiveAnimatedMesh {
public:
    virtual CEngineInternalPrimitiveMorphInfo* GetMorphInfo();
    CEngineInternalPrimitiveMorphInfo Morph;                             // +0x128
};
#endif
#endif
