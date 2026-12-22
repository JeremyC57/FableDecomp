// CRegion::RemoveMap(long map) -- drop a map id from the region's map list: STLport `Maps.erase(remove(Maps.begin(), Maps.end(), map))` (one-element erase of the remove result)
// Leaf: ?RemoveMap@CRegion@@QAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006BC160, 99 bytes (+13 int3 padding), thiscall, `ret 4`, no return value.
// Identity: the manifest's "std::vector<int>::erase" is descriptive (no callers: the PDB-public CRegion::RemoveMap is
//   reached only through data / other TUs). Ego_r.pdb ?RemoveMap@CRegion@@QAEXJ@Z; CRegion = { vector<long> Maps +0;
//   vector<long> VisMaps; CCharString Name; ... } and the neighbours are CRegion members (0x006BC290 transfers the three
//   bools at retail +0x54/+0x55/+0x56 = PDB AppearOnWorldMap.. with 12-byte STLport vectors/map; 0x006BC350
//   GetMiniMapRegionExitTextOffset).
// Callees: STLport __find(first, last, const long&, const random_access_iterator_tag&) 0x0050E540 (`__fastcall`, landed
//   global_Find0050e540, `ret 8`), memmove 0x00BFEAE6.
// Shape: `remove(first, last, v)` = `first = find(first, last, v); if (first == last) return first;
//   return remove_copy(++next, last, first, v);` with find's random_access tag temporary placed at the live `map`
//   argument slot (both pushes are `lea [map]`; the find body sits above under auto_inline(off) so VC7.1 sees it does
//   not write `map`), remove_copy inline (value re-read into ebx after the call), then the STLport single erase
//   `if (pos + 1 != end()) __copy_trivial(pos + 1, finish, pos); --finish;` -- the copy's own `last == first` test folds
//   into the end() compare, leaving one memmove and `add [edi+4],-4`. The source erases only the first slot of the
//   removed tail (the retail behaviour: duplicates past the first leave stale elements).
// B_SH_FIND_LONG (2026-12-22): the row-local STLport model is gone; std::remove and std::vector<long> are the shared ones. Bytes unchanged.
#define FABLE_RETAIL_STLP_REMOVE
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_STLP_FIND_NOINLINE_BODY
#define FABLE_RETAIL_STLP_VECTOR
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"

class CRegion {
public:
    std::vector<long> Maps;                                // +0x00
    std::vector<long> VisMaps;                             // +0x0C
    void RemoveMap(long map);
};

void CRegion::RemoveMap(long map)
{
    Maps.erase(std::remove(Maps.begin(), Maps.end(), map));
}