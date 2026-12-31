// CEngineWorldMap::DeleteMap() -- delete every engine map by index, shrink the map list to nothing and free the map grid
// Leaf: ?DeleteMap@CEngineWorldMap@@AAEXXZ
// Naming wave 29 (family ewm): the own row is the private overload ?DeleteMap@CEngineWorldMap@@AAEXXZ (Ego_r.pdb / FableWin.pdb; bound by
//   0x00B42E70 / 0x00B42ED0). Was the catalog name DeleteAllMaps.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B42C70, 154 bytes (+ int3 padding).
// Label: the manifest calls this "DeleteMap" too (the one-argument DeleteMap(long) is 0x00B42B10, which this body calls
//   for each index); renamed after what it does.
// Callees: CEngineWorldMap::DeleteMap(long) @ 0x00B42B10, memmove @ 0x00BFEAE6, the map list's InsertN(where, count,
//   const value&) @ 0x00B43F80 (manifest "std_vector_insert_ENavigatorType", propagated), operator delete @ 0x00BFE9BC.
// Layout (retail): Map (the short* grid) +0x0c, MapList (CArray<CEngineMap*>: begin, end, capacity) +0x20.
// Shape: the map count is re-derived every pass (unsigned compare); then `MapList.resize(0)` -- Dinkumware resize with
//   the default value `T()` materialised in the `push ecx` frame word, `if (n < size()) erase(begin() + n, end()); else
//   InsertN(end(), n - size(), value)` with the copy-down helper as an early-out (`cmp ecx,ecx ; jne`, GOTCHAS wave 17,
//   as the landed 0x005697C0); last `if (Map) { delete Map; Map = 0; }`.
#define FABLE_RETAIL_CENGINEWORLDMAP
#define FABLE_RETAIL_CENGINEWORLDMAP_DELETEMAP_ONE
#include "engine/CEngineWorldMap.h"

void CEngineWorldMap::DeleteMap()
{
    for (unsigned long i = 0; i < MapList.size(); ++i)
        DeleteMap(i);
    MapList.resize(0);
    if (Map) {
        delete Map;
        Map = 0;
    }
}
