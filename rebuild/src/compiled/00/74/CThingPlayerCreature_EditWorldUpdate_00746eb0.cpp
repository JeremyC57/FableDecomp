// CTCStealth::IsAbleToSneak() const -- whether the owning creature may sneak: not while it carries a weapon too heavy for it
// Leaf: ?IsAbleToSneak@CTCStealth@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00746EB0, 15 bytes, thiscall, plain `ret` (`mov ecx,[ecx+4] ; call 0x0085EF70 ; neg al ; sbb al,al ;
//   inc al`).
// Name (agent DEF13, 2026-12-06; def11_b1 ruling 4): Ego_r.pdb + FableWin.pdb ?IsAbleToSneak@CTCStealth@@QBE_NXZ (public const bool, no
//   arguments; engine/CTCStealth.h declares it). Evidence: (1) the address opens the CTCStealth TU (after NStealth::GetStabPosOnThing
//   0x00746DB0, before CTCStealth::GetPositionToMoveToForStabOn 0x00746EC0), and both PDBs place IsAbleToSneak at that seam (FableWin.pdb
//   0x02591C30 between GetStabPosOnThing 0x025916F0 and GetPositionToMoveToForStabOn 0x02591DF0; Ego_r.pdb 0x00759430 just before
//   GetStabPosOnThing 0x00759480 / GetPositionToMoveToForStabOn 0x00759570); (2) its only callers, CWorld::EAControlledCreatureStopSneaking /
//   StartSneaking 0x0062AA70 / 0x0062AB00, call it on the TCI_STEALTH component pointer; (3) the body reads the component's ParentThing (+0x04)
//   and returns the negation of NCreatureMode::IsCarryingTooHeavyWeapon 0x0085EF70 (Ego_r ?IsCarryingTooHeavyWeapon@NCreatureMode@@YI_NABVCThing@@@Z),
//   a const bool test with no argument, the shape of the one CTCStealth "IsAbleTo..." predicate the PDBs list besides
//   IsAbleToFlourishDangerThings (landed at 0x007471A0). Was the free stand-in ?EditWorldUpdate@@YI_NPAUS@@@Z over a local struct S.
// Layout: engine/CTCStealth.h over CTCBase.h (ParentThing +0x04 through the public inline GetParentThing); the define set of the landed
//   CTCStealth::HasFrameUpdate 0x00749410.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_ANGLE_BODIES
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_SQUARE_HELPER
#define FABLE_RETAIL_GFFASTONEOVERSQRT_ORIGINAL_UNION
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CTCStealth.h"
namespace NCreatureMode { bool FABLE_FASTCALL IsCarryingTooHeavyWeapon(const CThing& thing); }   // 0x0085EF70
bool CTCStealth::IsAbleToSneak() const
{
    return NCreatureMode::IsCarryingTooHeavyWeapon(GetParentThing()) ? false : true;     // retail `sbb al,al ; inc al` (`!x` gives sbb eax,eax)
}
