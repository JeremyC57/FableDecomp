// NCreatureMode::CModeCarryingGenericBox::IsAllowingPlayerSpecialMovementMoves() const -- false: no special moves while a box is carried.
// Leaf: ?IsAllowingPlayerSpecialMovementMoves@CModeCarryingGenericBox@NCreatureMode@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0073FBD0. Slot 9 of the class table 0x01267A54, the only table that holds it.
// Name: FableWin.pdb 024b8e10 + Ego_r.pdb (public symbol, folded with the other `return false` functions)
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#define FABLE_RETAIL_CCHARSTRING
#include "engine/NCreatureMode_CModeCarryingGenericBox.h"
namespace NCreatureMode {
bool CModeCarryingGenericBox::IsAllowingPlayerSpecialMovementMoves() const { return false; }
}
