// CGameScriptInterface::IsHeroNaked() const -- the hero is alive and wears no clothing
// Leaf: ?IsHeroNaked@CGameScriptInterface@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0089B330.
// Name: Ego_r.pdb and FableWin.pdb. The component behind interface type 0x5E is CTCHeroAttachableAppearanceModifiers.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_ISNAKED
#include "engine/CGameScriptInterface.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CPlayerManager.h"
#include "engine/CPlayer.h"
#include "engine/CThing.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CTCHeroAttachableAppearanceModifiers.h"

bool CGameScriptInterface::IsHeroNaked() const
{
    CThingPlayerCreature* hero = PlayerManager->GetMainPlayer().GetPControlledCreature();
    if (hero && !hero->IsDead()) {
        CTCHeroAttachableAppearanceModifiers* modifiers;
        if (hero->GetTC(TCI_HERO_ATTACHABLE_APPEARANCE_MODIFIERS, &modifiers))
            return modifiers->IsNaked();
    }
    return false;
}
