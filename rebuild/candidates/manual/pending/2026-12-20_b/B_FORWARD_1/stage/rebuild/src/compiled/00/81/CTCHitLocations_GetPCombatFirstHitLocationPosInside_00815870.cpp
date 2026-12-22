// CTCHitLocations::GetPCombatFirstHitLocationPosInside(const C3DVector&) const -- the const overload: the same query through the non-const one (0x008153C0)
// Leaf: ?GetPCombatFirstHitLocationPosInside@CTCHitLocations@@QBEPBVCHitLocation@NHitLocations@@ABVC3DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00815870.
// Name: Ego_r.pdb 0x0080EBA0 (5 bytes) + FableWin.pdb 0x024E7230. The landed caller 0x006AD700 binds it. Same form as the landed 0x00816AA0.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCHITLOCATIONS_POSINSIDE
#include "engine/CTCHitLocations.h"

const NHitLocations::CHitLocation* CTCHitLocations::GetPCombatFirstHitLocationPosInside(const C3DVector& pos) const
{
    return const_cast<CTCHitLocations*>(this)->GetPCombatFirstHitLocationPosInside(pos);
}
