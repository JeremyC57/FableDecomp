// NHitLocations::CHitLocation::GetHitKnockdownDeathActionType -- LF1 link-first respell (group 1)
// Leaf: ?GetHitKnockdownDeathActionType@CHitLocation@NHitLocations@@QBE?AW4EActionRegisteredType@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008152B0
// Name (LF1 link-first, 2026-12-19): Ego_r.pdb + FableWin.pdb NHitLocations::CHitLocation const accessor of its CHitLocationDef field; Ego_r order and spacing match retail 0x00815230..0x008152B0 (16-byte stride).
//   Was the stand-in `M` (made-up C008152b0 view).
#define FABLE_RETAIL_HITLOCATIONS_BOUND
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#include "engine/NHitLocations_CHitLocation.h"
EActionRegisteredType NHitLocations::CHitLocation::GetHitKnockdownDeathActionType() const
{
    return PDef->HitKnockdownDeathAction;
}
