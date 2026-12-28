// CTCHeroRangedAttacks::IsToUseFirstPersonTargetingMode() const -- true when a first person zoom mode is set for the projectile weapon
// Leaf: ?IsToUseFirstPersonTargetingMode@CTCHeroRangedAttacks@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00789AB0, 8 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Form: two returns; `return index != -1;` clears eax first (12 bytes).
// Layout: ProjectileWeaponFirstPersonZoomModeIndex +0x44.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_PEEKPLAYER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ANIMATION
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_INTERRUPTION
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_PLAYER_ISSPELLMODE
#define FABLE_RETAIL_CTCWEAPON
#define FABLE_RETAIL_FIRE_RANGED_WEAPON
#define FABLE_RETAIL_CTCSPECIALABILITIES
#define FABLE_RETAIL_IS_THING_ALIVE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CPlayer.h"
#include "engine/CTCCarrying.h"
#include "engine/CTCWeapon.h"
#include "engine/CTCSpecialAbilities.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/NCreatureMode.h"
#include "engine/CTCHeroRangedAttacks.h"
#include "engine/ThingAlive.h"

bool CTCHeroRangedAttacks::IsToUseFirstPersonTargetingMode() const
{
    if (ProjectileWeaponFirstPersonZoomModeIndex != -1)
        return true;
    return false;
}
