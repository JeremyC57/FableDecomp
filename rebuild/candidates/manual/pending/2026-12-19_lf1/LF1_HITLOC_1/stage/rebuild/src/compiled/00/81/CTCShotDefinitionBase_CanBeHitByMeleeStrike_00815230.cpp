// NHitLocations::CHitLocation::IsDefendableAgainstShots -- LF1 link-first respell (group 1)
// Leaf: ?IsDefendableAgainstShots@CHitLocation@NHitLocations@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00815230
// Name (LF1 link-first, 2026-12-19): Ego_r.pdb + FableWin.pdb NHitLocations::CHitLocation const accessor of its CHitLocationDef field; Ego_r order and spacing match retail 0x00815230..0x008152B0 (16-byte stride).
//   Was the stand-in `CanBeHitByMeleeStrike` (made-up CTCShotDefinitionBase view).
#define FABLE_RETAIL_HITLOCATIONS_BOUND
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#include "engine/NHitLocations_CHitLocation.h"
bool NHitLocations::CHitLocation::IsDefendableAgainstShots() const
{
    return PDef->DefendableAgainstShots;
}
