// std::vector<std::pair<long, C3DMeshVolume> >::push_back(const std::pair<long, C3DMeshVolume>& x) -- copy x at the end, or grow through _M_insert_overflow
// Leaf: ?push_back@?$vector@U?$pair@JVC3DMeshVolume@@@std@@V?$allocator@U?$pair@JVC3DMeshVolume@@@std@@@2@@std@@QAEXABU?$pair@JVC3DMeshVolume@@@2@@Z
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A734D0, 93 bytes, thiscall, `ret 4`.
// Identity: STLport 4.6 stl/_vector.h. The vector of CPhysicsMesh::NavigationContainmentVolumes, CVectorMap<long, C3DMeshVolume>
//   (Ego_r.pdb): it grows through 0x00A72CC0, which is landed under this vector, and its only caller is the map's Insert 0x00A737B0.
//   FableWin.pdb lists CArray's push_back for the pair; compiled as a member of its own that one is a jump to this body.
// Callees: CCharString's copy constructor 0x0099EC30, _M_insert_overflow 0x00A72CC0 (the same unit, /Gr).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DMeshVolume.h"

template void std::vector<std::pair<long, C3DMeshVolume> >::push_back(const std::pair<long, C3DMeshVolume>&);
