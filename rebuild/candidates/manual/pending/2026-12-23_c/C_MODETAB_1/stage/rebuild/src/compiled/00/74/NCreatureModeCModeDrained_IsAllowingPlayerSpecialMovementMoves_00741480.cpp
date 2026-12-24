// NCreatureMode::CModeDrained::IsAllowingPlayerSpecialMovementMoves() const -- false: no special moves while the creature is drained.
// Leaf: ?IsAllowingPlayerSpecialMovementMoves@CModeDrained@NCreatureMode@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00741480. Slot 9 of the class table 0x01268234, the only table that holds it.
// Name: FableWin.pdb 024bdc00 + Ego_r.pdb (public symbol, folded with the other `return false` functions)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/NCreatureMode_CModeDrained.h"
bool NCreatureMode::CModeDrained::IsAllowingPlayerSpecialMovementMoves() const { return false; }
