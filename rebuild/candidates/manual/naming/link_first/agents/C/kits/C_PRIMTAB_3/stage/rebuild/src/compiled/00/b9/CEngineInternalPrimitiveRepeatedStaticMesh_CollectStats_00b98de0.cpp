// CEngineInternalPrimitiveRepeatedStaticMesh::CollectStats(std::map<unsigned long, unsigned long>& stats, EEnginePrimitiveStatIndex stat_index, unsigned long flags) const
//   -- hand the mesh to the static CEngineInternalPrimitiveMeshBase::CollectStats
// Leaf: ?CollectStats@CEngineInternalPrimitiveRepeatedStaticMesh@@UBEXAAV?$map@KKU?$less@K@std@@V?$allocator@U?$pair@$$CBKK@std@@@2@@std@@W4EEnginePrimitiveStatIndex@@K@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B98DE0, slot 2 of the class table 0x012A3F4C. Name: Ego_r.pdb and FableWin.pdb.
// Callee: 0x00BEC680 (mesh in ecx, stats in edx, stat_index and flags on the stack).
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEMESHBASE_COLLECTSTATS
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DBOUNDINGBOX
#define FABLE_RETAIL_C3DBOUNDINGSPHERE
#define FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVEREPEATEDSTATICMESH
#include "engine/CEngineInternalPrimitiveRepeatedStaticMesh.h"
#include "engine/CEngineInternalPrimitiveMeshBase.h"

void CEngineInternalPrimitiveRepeatedStaticMesh::CollectStats(std::map<unsigned long, unsigned long>& stats, EEnginePrimitiveStatIndex stat_index, unsigned long flags) const
{
    CEngineInternalPrimitiveMeshBase::CollectStats(*MeshInfo, stats, stat_index, flags);
}
