// CTCWeapon::GetUnsheatheAnim() const: the unsheathe animation name of the weapon definition: the "normal" one while the owner is moving, the "combat" one while it stands still.
// Leaf: ?GetUnsheatheAnim@CTCWeapon@@QBEABVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005DA540, length 96 bytes. Caller: 0x0069F980. Name: all three PDBs.
// Callees: CThing::GetPos() const 0x004C73D0. Constant: DELTA_NOTIONAL_ZERO 0x0129BA3C (1e-4f, multiplied by itself at run time).
// Layout: CTCWeapon::WeaponDef +0x0C, the two strings of CWeaponDef at +0xD8 / 0xD4; CTCPhysicsBase::OldPosition +0x18.
// Shape: the statement of FableWin.pdb's function: GetPos() - GetPhysicsTC()->GetLastPosition(), IsNonZero(). The squares are added in the order Z, Y, X
//   (0x005DA562), which is the header's FABLE_RETAIL_C3DVECTOR_ISNONZERO_ZYX text.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_ISNONZERO_ZYX
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_LASTPOSITION
#define FABLE_RETAIL_CTCWEAPON
#define FABLE_RETAIL_CTCWEAPON_MEMBERS
#define FABLE_RETAIL_CTCWEAPON_ONCREATE
#define FABLE_RETAIL_CTCWEAPON_SHEATHEANIMS_DECL
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CWeaponDef.h"
#include "engine/CTCWeapon.h"

const CCharString& CTCWeapon::GetUnsheatheAnim() const
{
    if ((ParentThing->GetPos() - ParentThing->GetPhysicsTC()->GetLastPosition()).IsNonZero())
        return WeaponDef->UnsheatheToNormalAnim;
    return WeaponDef->UnsheatheToCombatAnim;
}
