// std::vector<CEngineSceneGridCell*>::resize(size_type n, CEngineSceneGridCell* const& x) -- STLport 4.6 resize: erase(begin() + n, end())
// when shrinking (the POD tail copied down with memmove, then the new finish), else _M_fill_insert(end(), n - size(), x) @ 0x00B97250.
// Leaf: ?resize@?$vector@PAVCEngineSceneGridCell@@V?$allocator@PAVCEngineSceneGridCell@@@std@@@std@@QAEXIABQAVCEngineSceneGridCell@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B97A80, 87 bytes, `ret 8`.
// Name (NFB13 run rsz, D-NFB12-1): was the made-up ?Resize_CRetailVector_00b97a80@CRetailVector_00b97a80@@QAEXKABJ@Z over a long-element
//   model. Ego_r.pdb names ?resize@?$vector@PAVCEngineSceneGridCell@@...@@QAEXIPAVCEngineSceneGridCell@@@Z (its Dinkumware by-value form);
//   the repo's STLport spelling takes the value by const reference (EXTRA_RULES 2026-11-20; as landed 0x004428F0 resize<long>). Only
//   caller: CEngineSceneGrid::CEngineSceneGrid 0x00B93EB0 (GridCells.resize(Size * Size, 0)). _M_fill_insert is 0x00B97250's self.
// Bytes: the STLport header's own resize body, explicitly instantiated (as 0x004428F0).
#include "stlport/fable_containers.h"

class CEngineSceneGridCell;

template void std::vector<CEngineSceneGridCell*>::resize(unsigned int, CEngineSceneGridCell* const&);
