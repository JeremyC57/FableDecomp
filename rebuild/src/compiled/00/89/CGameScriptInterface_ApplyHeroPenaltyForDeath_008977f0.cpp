// CGameScriptInterface::ApplyHeroPenaltyForDeath() const -- applies the death penalty to the stats and to the experience of the live hero
// Leaf: ?ApplyHeroPenaltyForDeath@CGameScriptInterface@@UBEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008977F0, length 141 bytes.
// Callees: CPlayerManager::GetMainPlayer 0x00449970, CPlayer::GetPControlledCreature 0x00487DC0, the component map's LowerBound 0x0040F020,
//          CTCHeroStats::ApplyPenaltyForDeath 0x0057DE14, CTCHeroExperience::ApplyPenaltyForDeath 0x006D6340.
// Name: Ego_r.pdb and FableWin.pdb.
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
#define FABLE_RETAIL_CTCHEROSTATS_APPLYPENALTYFORDEATH
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_CTCHEROEXPERIENCE_APPLYPENALTYFORDEATH_DECL
#include "engine/CThingPlayerCreature.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"
#include "engine/CTCHeroStats.h"
#include "engine/CTCHeroExperience.h"
#include "engine/CGameScriptInterface.h"

void CGameScriptInterface::ApplyHeroPenaltyForDeath() const
{
    CThingPlayerCreature* hero = PlayerManager->GetMainPlayer().GetPControlledCreature();
    if (hero && !hero->IsDead()) {
        CTCHeroStats* stats;
        if (hero->GetTC(TCI_HERO_STATS, &stats))
            stats->ApplyPenaltyForDeath();
        CTCHeroExperience* experience;
        if (hero->GetTC(TCI_HERO_EXPERIENCE, &experience))
            experience->ApplyPenaltyForDeath();
    }
}
