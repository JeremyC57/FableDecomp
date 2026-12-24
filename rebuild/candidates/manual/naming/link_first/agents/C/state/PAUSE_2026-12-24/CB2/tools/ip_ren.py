import glob
H={
'00bc2460':'''// CEngineInternalPrimitiveParticleMeshGroup::PrimTypeMatchesGroup(long) -- true for the group's own particle type
// Leaf: ?PrimTypeMatchesGroup@CEngineInternalPrimitiveParticleMeshGroup@@UAE_NJ@Z
// Identity: slot 29 of CEngineInternalPrimitiveParticleMeshGroup's vftable 0x012A61FC and of no other table; the spelling is in Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVEPARTICLEMESHGROUP
#include "engine/CEngineInternalPrimitiveParticleMeshGroup.h"
bool CEngineInternalPrimitiveParticleMeshGroup::PrimTypeMatchesGroup(long type)
{
    return type == ENGINE_PRIMITIVE_PARTICLE_MESH;
}
''',
'00be1b80':'''// CEngineInternalPrimitive2DViewport::GetRenderLayerMask() const -- the 2D render layer bit
// Leaf: ?GetRenderLayerMask@CEngineInternalPrimitive2DViewport@@UBEKXZ
// Identity: slot 28 of CEngineInternalPrimitive2DViewport's vftable 0x012A7F14 and of no other table; the spelling is in Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVE2DVIEWPORT
#include "engine/CEngineInternalPrimitive2DViewport.h"
unsigned long CEngineInternalPrimitive2DViewport::GetRenderLayerMask() const
{
    return 0x80000000;
}
''',
'00b9c650':'''// CEngineInternalPrimitiveOcclusionBase::GetAsOcclusionPrimitive() -- the occlusion part of a primitive that has one: itself
// Leaf: ?GetAsOcclusionPrimitive@CEngineInternalPrimitiveOcclusionBase@@UAEPAV1@XZ
// Identity: slot 27 of CEngineInternalPrimitiveOcclusionBase's vftable 0x012A3ED4, inherited by its derived classes' tables; the spelling is in Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVEOCCLUSIONBASE
#include "engine/CEngineInternalPrimitiveOcclusionBase.h"
CEngineInternalPrimitiveOcclusionBase* CEngineInternalPrimitiveOcclusionBase::GetAsOcclusionPrimitive()
{
    return this;
}
''',
'00bec8b0':'''// CEngineInternalPrimitiveMeshBase::CollectStats(stats, stat_index, flags) const -- forwards the primitive's MeshInfo (+0x50) to the static overload 0x00BEC680
// Leaf: ?CollectStats@CEngineInternalPrimitiveMeshBase@@UBEXAAV?$map@KKU?$less@K@std@@V?$allocator@U?$pair@$$CBKK@std@@@2@@std@@W4EEnginePrimitiveStatIndex@@K@Z
// Identity: slot 2 of CEngineInternalPrimitiveMeshBase's vftable 0x012A41D4, inherited by its derived classes' tables; the spelling is in Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVEMESHBASE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEMESHBASE_COLLECTSTATS
#include "engine/CEngineInternalPrimitiveMeshBase.h"
void CEngineInternalPrimitiveMeshBase::CollectStats(std::map<unsigned long,unsigned long>& stats, EEnginePrimitiveStatIndex stat_index, unsigned long flags) const
{
    CollectStats(*MeshInfo, stats, stat_index, flags);
}
'''}
for a,t in H.items(): open(glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0],'w',newline='').write(t)
