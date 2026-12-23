// CEngineInternalPrimitiveMeshBase::CollectStats(stats, stat_index, flags) const -- forwards the primitive's MeshInfo (+0x50) to the static overload 0x00BEC680
// Leaf: ?CollectStats@CEngineInternalPrimitiveMeshBase@@UBEXAAV?$map@KKU?$less@K@std@@V?$allocator@U?$pair@$$CBKK@std@@@2@@std@@W4EEnginePrimitiveStatIndex@@K@Z
// Identity: slot 2 of CEngineInternalPrimitiveMeshBase's vftable 0x012A41D4, inherited by its derived classes' tables; the spelling is in Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVEMESHBASE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEMESHBASE_COLLECTSTATS
#include "engine/CEngineInternalPrimitiveMeshBase.h"
void CEngineInternalPrimitiveMeshBase::CollectStats(std::map<unsigned long,unsigned long>& stats, EEnginePrimitiveStatIndex stat_index, unsigned long flags) const
{
    CollectStats(*MeshInfo, stats, stat_index, flags);
}
