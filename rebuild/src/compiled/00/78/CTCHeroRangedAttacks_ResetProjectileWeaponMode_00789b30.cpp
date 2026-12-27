// CTCHeroRangedAttacks::ResetProjectileWeaponMode() -- leaves the first-person mode; a fire cycle that is in progress goes on in the third-person mode
// Leaf: ?ResetProjectileWeaponMode@CTCHeroRangedAttacks@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00789B30, 97 bytes, thiscall, plain `ret`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Calls: CThing::GetPlayer 0x004C7A30, CPlayer::RemoveMode 0x00634190, HasMode 0x00634160, AddMode 0x006345C0.
#define FABLE_RETAIL_FIRE_RANGED_WEAPON
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_PLAYER_REMOVEMODE
#include "engine/CThing.h"
#include "engine/CPlayer.h"
#include "engine/EPlayerMode.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCHeroRangedAttacks.h"

void CTCHeroRangedAttacks::ResetProjectileWeaponMode()
{
    ProjectileWeaponFirstPersonZoomModeIndex = -1;
    GetParentThing().GetPlayer().RemoveMode(PLAYER_MODE_USE_PROJECTILE_WEAPON);
    if (FireCycleInProgress) {
        if (!GetParentThing().GetPlayer().HasMode(PLAYER_MODE_USE_PROJECTILE_WEAPON_THIRD_PERSON) && !GetParentThing().GetPlayer().HasMode(PLAYER_MODE_PC_PROJECTILE_WEAPON_THIRD_PERSON_AIMING))
            GetParentThing().GetPlayer().AddMode(PLAYER_MODE_USE_PROJECTILE_WEAPON_THIRD_PERSON, false);
    }
}
