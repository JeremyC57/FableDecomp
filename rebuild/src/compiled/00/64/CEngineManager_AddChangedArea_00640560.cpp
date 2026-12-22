// CEngineManager::AddChangedArea(const C2DBoxI& area) -- queue a changed world area (push_back onto ChangedAreas)
// Leaf: ?AddChangedArea@CEngineManager@@QAEXABVC2DBoxI@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00640560, 69 bytes (+ int3 padding), `ret 4`.
// Identity: Ego_r.pdb `?AddChangedArea@CEngineManager@@QAEXABVC2DBoxI@@@Z`; the one caller is CWorldMap::HeightAreaChanged
// 0x004FEB70 (`CTBaseSingleton<CEngineManager>::Get()` 0x00436FB0 then this). Catalog label "std_vector_push_back" is
// the inlined body.
// Layout: Ego_r.pdb CEngineManager { vptr; list<CIEngine*> Engines; vector<C2DBoxI> ChangedAreas }; the retail STLport
// list is one 4-byte node pointer (the landed AddMap 0x006403A0 model: sentinel at +4), so ChangedAreas sits at +8 (PDB
// +0x10). No engine header exists; modelled locally.
// Callees: the vector's STLport _M_insert_overflow(pos, x, const __true_type&, size_type, bool) @ 0x00640670 (`ret 14h`).
// Shape: STLport push_back inline: placement-new null test with C2DBoxI's implicit copy (four dwords through esi), else
// _M_insert_overflow with the empty __true_type tag homed in the dead `area` argument slot (needs the real
// _M_insert_overflow body out of line in the TU, as for vector<CThingMap*> at 0x00639170).
// B_SH_VECOVF_POD (2026-12-22): the vector is the shared STLport one, so the growth call binds the home by its name. Bytes unchanged.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CEngineManager.h"

void CEngineManager::AddChangedArea(const C2DBoxI& area)
{
    ChangedAreas.push_back(area);
}
