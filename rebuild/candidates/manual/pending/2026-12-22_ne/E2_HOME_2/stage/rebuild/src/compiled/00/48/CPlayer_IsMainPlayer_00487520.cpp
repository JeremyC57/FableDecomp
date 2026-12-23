// CPlayer::IsMainPlayer at 0x00487520.
// Leaf: ?IsMainPlayer@CPlayer@@QBE_NXZ
// Flags: /O2 /Oy
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_PLAYER_ISMAINPLAYER_OUTOFLINE
#include "engine/CPlayerManager.h"
#include "engine/CPlayer.h"

inline bool CPlayer::IsMainPlayer() const
{
    long number = Number;
    return number == PlayerManager->GetMainPlayerNumber() ? true : false;
}

namespace {
// Inline-budget: scaffolding, not retail: makes this object emit the function above as the pick-any copy its callers have. Internal to this TU; never called.
typedef bool (CPlayer::*FunctionPtr)() const;
FunctionPtr AddressOfFunction() { return &CPlayer::IsMainPlayer; }
}
