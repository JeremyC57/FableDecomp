// CTCHeroStats::ApplyPenaltyForDeath() -- takes the hero-stats definition's renown and money losses on death off the hero (always as losses, whatever their sign)
// Leaf: ?ApplyPenaltyForDeath@CTCHeroStats@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0057DE14, length 67 bytes.
// Callees: CTCBase::GetDefinitionManager() const 0x006869D0 (twice), CTCHeroStats::AddRenown(long) 0x0057D8BE,
//          CTCHeroStats::AddMoney(long, bool) 0x0057B327 (names: Ego_r.pdb and FableWin.pdb).
// The game definition manager holds the hero-stats definition at +0xDC; RenownLossOnDeath stands at +0x54 and MoneyLossOnDeath at +0x58.
// Shape: `-abs(x)` is the intrinsic `cdq ; xor ; sub ; neg`; the definition manager is fetched again for the second penalty (two calls, as written).
// The second penalty reads the definition through a named pointer: without it the middle load stands in ecx, Fable.exe has it in eax.
#include <stdlib.h>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCHEROSTATS_BRIBE
#define FABLE_RETAIL_CTCHEROSTATS_ADDMONEY
#define FABLE_RETAIL_CTCHEROSTATS_ADDRENOWN
#define FABLE_RETAIL_CTCHEROSTATS_APPLYPENALTYFORDEATH
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER_HEROSTATSDEF
#include "fable_string.h"
#include "engine/CTCHeroStats.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CHeroStatsDef.h"

void CTCHeroStats::ApplyPenaltyForDeath()
{
    AddRenown(-abs(GetDefinitionManager().PHeroStatsDef->RenownLossOnDeath));
    const CHeroStatsDef* def = GetDefinitionManager().PHeroStatsDef;
    AddMoney(-abs(def->MoneyLossOnDeath), true);
}
