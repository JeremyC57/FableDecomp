// Leaf: ?RemoveHousePosition@CTCHeroStats@@QAEXABVCRegion@@ABVC3DVector@@@Z
// CTCHeroStats::RemoveHousePosition(const CRegion*, const C3DVector&) -- forgets the remembered house of this region that lies within one unit (2D) of the position
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12). Member accesses x/y/z respelled to the PDB X/Y/Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0057ADF7, 92 bytes. Single caller 0x006C18F6.
// Callee: vector<pair<const CRegion*, C3DVector>>::erase(iterator) @ 0x0057FD32 (`this` = the vector, kept in ecx
//         through the loop; the returned iterator is dropped).
// Globals: 1.0f @ 0x0122DED8.
//
// Shape: the vector addressed once (`mov eax,ecx ; lea ecx,[eax+160h]`), first and last loaded before the empty test
// (last cached in esi: nothing in the loop writes memory), the position argument fetched only once the vector is
// non-empty. The 16-byte records are matched on the region pointer, then on the squared XY distance: both
// differences go into named float locals first (`fld x ; fsub ; fld y ; fsub`), squared and summed with the X square
// first (`fld st(1) ; fmul st(2)` twice, `faddp`: `d = dx*dx ; d += dy*dy` -- the one-expression `dx*dx + dy*dy`
// squares the top of stack, dy, first), compared `< 1.0f` (`test ah,5 ; jnp`), and both locals popped. A hit
// erases the record and returns.
// Layout: retail HousePositions is +0x160 (PDB +0x174: the map, three vectors and nothing else ahead are 4 bytes
// smaller each in retail -- 0x14 lower here); record = pair<const CRegion*, C3DVector> (0x10 bytes).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCHEROSTATS_SERIALISE
#define FABLE_RETAIL_CTCHEROSTATS_HOUSEPOSITIONS_ONE
#define FABLE_RETAIL_CTCHEROSTATS_REMOVEHOUSEPOSITION_ONE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/C3DVector.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CTCHeroStats.h"
#pragma optimize("s", on)

typedef std::vector<std::pair<const CRegion*, C3DVector> > CHousePositionVector;

void CTCHeroStats::RemoveHousePosition(const CRegion& region, const C3DVector& position)
{
    for (CHousePositionVector::iterator it = HousePositions.begin(); it != HousePositions.end(); ++it) {
        if (it->first == &region) {
            float dx = it->second.X - position.X;
            float dy = it->second.Y - position.Y;
            float distanceSquared = dx * dx;
            distanceSquared += dy * dy;
            if (distanceSquared < 1.0f) {
                HousePositions.erase(it);
                return;
            }
        }
    }
}
