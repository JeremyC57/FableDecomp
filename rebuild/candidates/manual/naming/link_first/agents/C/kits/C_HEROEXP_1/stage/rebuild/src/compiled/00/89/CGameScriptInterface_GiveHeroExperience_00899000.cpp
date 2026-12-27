// CGameScriptInterface::GiveHeroExperience(long amount) const -- gives experience points to the hero, when there is one and it is alive
// Leaf: ?GiveHeroExperience@CGameScriptInterface@@UBEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00899000, 95 bytes, thiscall, `ret 4`.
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
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_COLLISION
#include "engine/CThingPlayerCreature.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"
#include "engine/CTCHeroExperience.h"
#include "engine/CGameScriptInterface.h"

void CGameScriptInterface::GiveHeroExperience(long amount) const
{
    CThingPlayerCreature* hero = PlayerManager->GetMainPlayer().GetPControlledCreature();
    CTCHeroExperience* experience;
    if (hero && !hero->IsDead() && hero->GetTC(TCI_HERO_EXPERIENCE, &experience))
        experience->AddExperience(amount);
}
