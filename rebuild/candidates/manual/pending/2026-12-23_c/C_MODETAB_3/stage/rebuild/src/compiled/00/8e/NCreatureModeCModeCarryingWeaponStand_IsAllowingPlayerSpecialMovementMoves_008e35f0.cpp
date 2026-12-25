// NCreatureMode::CModeCarryingWeaponStand::IsAllowingPlayerSpecialMovementMoves() const -- true (`mov al,1 ; ret`)
// Leaf: ?IsAllowingPlayerSpecialMovementMoves@CModeCarryingWeaponStand@NCreatureMode@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008E35F0, slot 9 of the class table 0x012856E4; no other caller.
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
#include "engine/NCreatureMode_CModeCarryingWeaponStand.h"
bool NCreatureMode::CModeCarryingWeaponStand::IsAllowingPlayerSpecialMovementMoves() const { return true; }
