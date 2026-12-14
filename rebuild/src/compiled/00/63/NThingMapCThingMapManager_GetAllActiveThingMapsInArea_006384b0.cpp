// NThingMap::CThingMapManager::GetAllActiveThingMapsInArea(const C2DBoxI& area, std::vector<CThingMap*>& maps) const -- collect every active thing map whose area overlaps the given box
// Grade: RELOCATION_MATCH (no /Oa) -- same-TU noinline stand-ins: a read-only C2DBoxI::Overlapping (VC7.1 then keeps info->PThingMap in edi across the call, as retail; this was the /Oa effect) and vector::resize(n, x) (the null temporary's address no longer escapes), with the real _M_insert_overflow body. Earlier: /Oa 133v132 with ebx/ebp swapped, plain 127v132.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006384B0, 132 bytes (+ int3 padding), `ret 8`.
// Identity: Ego_r.pdb `?GetAllActiveThingMapsInArea@CThingMapManager@NThingMap@@QBEXABVC2DBoxI@@AAV?$vector@PAVCThingMap@
// NThingMap@@...@Z`; the body walks ActiveThingMaps (+0x14/+0x18) and tests each map's area. The catalog label
// "CThingMapManager_GetOverlappingThings" is descriptive.
// Callees: vector<CThingMap*>::resize(size_type, const value_type&) @ 0x00639730 (out of line; catalogued as the propagated
// vector<unsigned int>::resize), C2DBoxI::Overlapping(const C2DBoxI&) const @ 0x004FAB40 (out of line, `ret 4`), the vector's
// STLport _M_insert_overflow(pos, x, const __true_type&, size_type, bool) @ 0x00639170 (`ret 14h`).
// Layout (retail; engine/CThingMapManager.h carries the Ego_r.pdb CArray offsets, whose containers are 4 bytes wider, so it
// does not fit -- the landed GetThingMapAt 0x00637A80 / AddGameMapWithArea 0x006381A0 models): ActiveThingMaps
// {first, last} at +0x14/+0x18, each entry a CThingMapInfo whose first member is the CThingMap; the map's area at +0x20.
// Shape: `maps.resize(0)` is STLport's inline `resize(n) { resize(n, T()); }` (the null pointer temporary in a frame word);
// `this` is parked in a frame word because esi carries the entry; the box is re-read from its argument slot per pass and
// the end pointer re-read from `this`. push_back is inlined: the in-place copy behind the placement-new null test and
// `add [finish],4`, else _M_insert_overflow with x bound straight to the entry's PThingMap member and the empty
// __true_type tag homed in the dead `maps` argument slot (needs the real _M_insert_overflow body out of line in the TU).
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   The real STLport _M_insert_overflow body (0x00639170 for T = CThingMap*), out of line in the TU.
//   Same-TU stand-in for vector::resize(n, x) 0x00639730 (truncates or appends copies; never keeps `x`).
//   Same-TU stand-in for C2DBoxI::Overlapping 0x004FAB40 (read-only).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/006384b0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// 006384b0 NThingMap::CThingMapManager::GetAllActiveThingMapsInArea
// Leaf: ?GetAllActiveThingMapsInArea@CThingMapManager@NThingMap@@QBEXABVC2DBoxI@@AAV?$vector@PAVCThingMap@NThingMap@@V?$allocator@PAVCThingMap@NThingMap@@@std@@@std@@@Z
// Descriptive: one-source:caller. 00639730 The frozen active-map manager at 006384b0 uses the two-argument map vector resize. The caller supplies a pointer by const reference and both donors also have the one-argument wrapper.
#define FABLE_RETAIL_MAP_VALIDATE
#define FABLE_RETAIL_CTHINGMAPMANAGER_GETALLACTIVETHINGMAPSINAREA
#define FABLE_RETAIL_C2DBOXI_OVERLAPPING
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_TRIVIAL_BACKWARD_PASS22
#define FABLE_RETAIL_STLP_ORIGINAL_TRUE_UNINIT_COPY_PASS22
#define FABLE_RETAIL_CTHINGMAPMANAGER_PLACE_PASS27
#define FABLE_RETAIL_CTHINGMAPMANAGER
#include "rebuild_abi.h"
#include <stdlib.h>
#include "engine/CThingMapManager.h"

inline const C2DBoxI& NThingMap::CThingMap::GetArea() const { return Area; }

inline bool C2DBoxI::Overlapping(const C2DBoxI& other) const
{
    return abs((TLX + (BRX - TLX) / 2) - (other.TLX + (other.BRX - other.TLX) / 2)) <= (BRX - TLX) / 2 + (other.BRX - other.TLX) / 2
        && abs((TLY + (BRY - TLY) / 2) - (other.TLY + (other.BRY - other.TLY) / 2)) <= (BRY - TLY) / 2 + (other.BRY - other.TLY) / 2;
}

namespace NThingMap {

void CThingMapManager::GetAllActiveThingMapsInArea(const C2DBoxI& area, std::vector<CThingMap*>& maps) const
{
    maps.resize(0);
    for (CArray<CThingMapInfo*>::const_iterator it = ActiveThingMaps.begin(); it != ActiveThingMaps.end(); ++it) {
        CThingMapInfo* info = *it;
        if (info->PThingMap->GetArea().Overlapping(area))
            maps.push_back(info->PThingMap);
    }
}

}
