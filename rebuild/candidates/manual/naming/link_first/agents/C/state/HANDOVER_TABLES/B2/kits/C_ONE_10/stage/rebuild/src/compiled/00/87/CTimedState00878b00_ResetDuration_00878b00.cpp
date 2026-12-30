// NCameraModes::CProjectileWeapon::SetShotFired() -- starts the timer of the shot: three seconds in frames
// Leaf: ?SetShotFired@CProjectileWeapon@NCameraModes@@QAEXXZ
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00878B00, length 28 bytes.
// Callees: __ftol2 @ 0x00BFEA70. Globals: the frame-rate long @ 0x01375550 (`fild`, the same
// divisor CAIStateGroup_BuyFromSeller::IsRunnable uses), the literal 3.0f in the float pool
// @ 0x012777F4. `fild [g] ; fmul [pool]` is `g * 3.0f` (the literal is the right operand);
// the truncated result lands at +0xa4. The manifest label (BoughtSomething) is propagated
// from an unrelated body; the class is named by what it does.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER
#define FABLE_RETAIL_NCAMERAMODES_MODE_VIRTUAL_MODEL
#define FABLE_RETAIL_NCAMERAMODES_CPROJECTILEWEAPON_SETSHOTFIRED_ONE
#include "engine/NCameraModes_CProjectileWeapon.h"
#include "engine/CMainGameComponent.h"

void NCameraModes::CProjectileWeapon::SetShotFired()
{
    ShotFiredTimer = (long)(CMainGameComponent::GetConstantFPS() * 3.0f);
}
