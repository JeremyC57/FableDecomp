// PLAN7 Q1 (2026-12-18): the body now defines the member on engine/CGameScriptInterface.h under its PDB name (Ego_r.pdb / FableWin.pdb),
// with the callee classes from their shared headers in place of the row-local stand-ins (kit Q1_GSI_1 proves it against HEAD).
// Leaf: ?SetGuildSealRecallLocation@CGameScriptInterface@@UBEXABVC3DVector@@M@Z
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_GUILDSEALRECALLPOS
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CGameScriptInterface.h"
#include "fable_string.h"
#include "engine/CWorld.h"

void CGameScriptInterface::SetGuildSealRecallLocation(const C3DVector& pos, float angle_xy) const
{
    World->GuildSealRecallPos = pos;
    World->GuildSealRecallAngleXY = angle_xy;
}
