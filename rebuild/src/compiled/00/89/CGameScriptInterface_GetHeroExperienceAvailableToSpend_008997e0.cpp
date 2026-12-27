// CGameScriptInterface::GetHeroExperienceAvailableToSpend() const -- the points that the hero can still spend; 0 without a living hero
// Leaf: ?GetHeroExperienceAvailableToSpend@CGameScriptInterface@@UBEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008997E0, 97 bytes, thiscall, plain `ret`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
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
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#include "engine/CThingPlayerCreature.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"
#include "engine/CTCHeroExperience.h"
#include "engine/CGameScriptInterface.h"

long CGameScriptInterface::GetHeroExperienceAvailableToSpend() const
{
    const CThingPlayerCreature* hero = PlayerManager->GetMainPlayer().PeekPControlledCreature();
    if (hero && !hero->IsDead())
    {
        const CTCHeroExperience* tc;
        hero->PeekTC(TCI_HERO_EXPERIENCE, &tc);
        if (tc)
            return tc->GetExperiencePointsAvailableToSpend();
    }
    return 0;
}
