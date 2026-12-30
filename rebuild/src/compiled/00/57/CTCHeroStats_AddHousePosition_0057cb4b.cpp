// Leaf: ?AddHousePosition@CTCHeroStats@@QAEXABVCRegion@@ABVC3DVector@@@Z
// CTCHeroStats::AddHousePosition(const CRegion*, const C3DVector&) -- remembers a house position for a region
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0057CB4B, 51 bytes. Single caller 0x006C1871.
// Callee: vector<pair<const CRegion*, C3DVector>>::push_back(const value_type&) @ 0x00581132.
//
// Shape: a frame-pointer size TU (#pragma optimize("y", off) + optimize("s", on): `push ebp ; mov ebp,esp ; sub esp,10h
// ... leave`). The 16-byte record is a pair temporary built in the frame from the region and a copy of the position
// through eax/edx (the y store scheduled after the push) -- C3DVector's memberwise user copy constructor; the implicit
// copy is a `movsd` block through esi/edi. Its address is pushed and the vector addressed with `add ecx,160h` (`this`
// reused as the vector pointer).
// Layout: retail HousePositions +0x160 (PDB +0x174); see RemoveHousePosition (0x0057ADF7).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCHEROSTATS_SERIALISE
#define FABLE_RETAIL_CTCHEROSTATS_HOUSEPOSITIONS_ONE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/C3DVector.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CTCHeroStats.h"
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
#pragma optimize("y", off)
typedef std::pair<const CRegion*, C3DVector> CHousePosition;
extern template void std::vector<CHousePosition>::push_back(const CHousePosition&);   // 0x00581132
void CTCHeroStats::AddHousePosition(const CRegion& region, const C3DVector& position)
{
    HousePositions.push_back(CHousePosition(&region, position));
}
