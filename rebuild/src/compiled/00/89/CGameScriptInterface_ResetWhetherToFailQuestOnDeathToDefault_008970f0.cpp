// CGameScriptInterface::ResetWhetherToFailQuestOnDeathToDefault() const -- a death of the live hero fails the quest again
// Leaf: ?ResetWhetherToFailQuestOnDeathToDefault@CGameScriptInterface@@UBEXXZ
// Name: all three PDBs. Retail: Fable.exe (TLC, VC7.1) @ 0x008970F0, 84 bytes.
// Callees: CPlayerManager::GetMainPlayer 0x00449970, CPlayer::GetPControlledCreature 0x00487DC0, the LowerBound of the component map 0x0040F020,
// CTCHeroStats::ResetWhetherToFailQuestOnDeathToDefault 0x0057A5B6.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCHEROSTATS_BRIBE
#define FABLE_RETAIL_CTCHEROSTATS_RESETDEATHDEFAULTS
#include "engine/CThingPlayerCreature.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"
#include "engine/CTCHeroStats.h"
#include "engine/CGameScriptInterface.h"

void CGameScriptInterface::ResetWhetherToFailQuestOnDeathToDefault() const
{
    CThingPlayerCreature* hero = PlayerManager->GetMainPlayer().GetPControlledCreature();
    if (hero && !hero->IsDead()) {
        CTCHeroStats* stats;
        if (hero->GetTC(TCI_HERO_STATS, &stats))
            stats->ResetWhetherToFailQuestOnDeathToDefault();
    }
}
