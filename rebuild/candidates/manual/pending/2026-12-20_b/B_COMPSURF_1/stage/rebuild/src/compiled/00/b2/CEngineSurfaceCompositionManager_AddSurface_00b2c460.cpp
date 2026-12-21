// CEngineSurfaceCompositionManager::AddSurface(CCompositeSurfaceInfo& info) -- gives a composite-surface request its cache entry on first use: allocates a CCompositeSurfaceCache owned by the manager, keeps a counted reference in CachedSurfaces and registers it as a bank resource
// Leaf: ?AddSurface@CEngineSurfaceCompositionManager@@QAEXAAVCCompositeSurfaceInfo@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B2C460, length 121 bytes, thiscall `ret 4`.
// Identity: Ego_r.pdb 0x009CD190 / FableWin.pdb 0x02D88F10 (same spelling). The landed stand-in class
//   `CEngineSurfaceCompositionManager_Methods` (row-local models of the list, the counted pointer and the cache) is withdrawn for the
//   shared headers (B3, 2026-12-20). Caller: CEngineInternalPrimitiveMorphInfo::InitialiseCompositeSurfaces @ 0x00BECBA0 (call 0x00BECC56).
// Callees: operator new @ 0x00BFEA1A (0x68 bytes), CCompositeSurfaceCache::CCompositeSurfaceCache(CEngineSurfaceCompositionManager&)
//   @ 0x00B2C400, CCountedPointer<CCompositeSurfaceCache>::Reset @ 0x00B2E290 (out of line), malloc @ 0x00BFEA0E (the 0x10-byte STLport
//   list node), CResourceBank::AddResource @ 0x009FC380 (the manager's CResourceBank base at offset 0).
// Body (FableWin.pdb 0x02D88F10, /Od, calls in order): Cache.IsNull(), new CCompositeSurfaceCache(*this), Cache.Reset, the list's
//   push_back, Cache's operator*, AddResource. Retail expands push_back (end() read before the node malloc, the null-tested placement
//   copy with `++Info->RefCount`, the four link stores).
#define FABLE_RETAIL_CENGINESURFACECOMPOSITIONMANAGER
#define FABLE_RETAIL_CENGINESURFACECOMPOSITIONMANAGER_MEMBERS
#define FABLE_RETAIL_CENGINESURFACECOMPOSITIONMANAGER_ADDSURFACE
#define FABLE_RETAIL_PASS22_STATIC_MESH_RENDER
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_DECL_ONLY
#include "engine/CEngineSurfaceCompositionManager.h"
#include "engine/CCompositeSurfaceCache.h"
#include "engine/CCompositeSurfaceInfo.h"

void CEngineSurfaceCompositionManager::AddSurface(CCompositeSurfaceInfo& info)
{
    if (info.Cache.IsNull()) {
        info.Cache.Reset(new CCompositeSurfaceCache(*this));
        CachedSurfaces.push_back(info.Cache);
        AddResource(*info.Cache);
    }
}
