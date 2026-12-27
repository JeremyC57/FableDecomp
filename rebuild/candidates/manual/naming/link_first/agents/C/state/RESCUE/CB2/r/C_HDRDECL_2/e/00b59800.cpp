// CEngineLocalDetailGenerator::CreateMap(CEngineMap* map) -- when the map has no local-detail cache map yet, construct one (0x70 bytes) for it
// Leaf: ?CreateMap@CEngineLocalDetailGenerator@@QAEXPAVCEngineMap@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B59800, length 64 bytes.
// Name: Ego_r.pdb and FableWin.pdb.
// Callees: operator new @ 0x00BFEA1A (non-throwing: the null result is kept as a null map), CLocalDetailCacheMap::CLocalDetailCacheMap(CEngineMap*)
// @ 0x00BDEFC0. Shape: `test [esi+4] ; jne` around the allocation, the null path stores the zero register,
// the constructed path stores eax; `this` is unused (`ret 4`, esi holds the map).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CENGINEMAP_LOCALDETAILCACHEMAP_ACCESS
#define FABLE_RETAIL_CLOCALDETAILCACHEMAP_CTOR_DECL
#define FABLE_RETAIL_CENGINELOCALDETAILGENERATOR_CREATEMAP
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CEngineMap.h"
#include "engine/CLocalDetailCacheMap.h"
#include "engine/CEngineLocalDetailGenerator.h"

void CEngineLocalDetailGenerator::CreateMap(CEngineMap* map)
{
    if (!map->GetLocalDetailCacheMap())
        map->SetLocalDetailCacheMap(new CLocalDetailCacheMap(map));
}
