// CTCCoopSpirit::SetMasterPlayer(const CPlayer&) -- remember the player this co-op spirit belongs to (Master +0x24).
// Leaf: ?SetMasterPlayer@CTCCoopSpirit@@QAEXABVCPlayer@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0066FA50, length 10 bytes, `ret 4`.
// Name: Ego_r.pdb 0x00677160 (10 bytes) and FableWin.pdb 0x020D55F0 (22 bytes), both ?SetMasterPlayer@CTCCoopSpirit@@QAEXABVCPlayer@@@Z,
// tc_coop_spirit.obj. Caller: CPlayer::SetupInitialPlayerMode 0x004887C0, on the CTCCoopSpirit of each found thing.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCCOOPSPIRIT_INTERFACE
#define FABLE_RETAIL_CTCCOOPSPIRIT_SETMASTERPLAYER
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCCoopSpirit.h"

void CTCCoopSpirit::SetMasterPlayer(const CPlayer& player)
{
    Master = const_cast<CPlayer*>(&player);
}
