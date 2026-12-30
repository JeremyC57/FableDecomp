// CGameScriptInterface::IsHeroNaked() const -- true when the living hero wears no clothes
// Leaf: ?IsHeroNaked@CGameScriptInterface@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0089B330; class table slot 188.
// Callees: CPlayerManager::GetMainPlayer 0x00449970, CPlayer::GetPControlledCreature 0x00487DC0, the const LowerBound of the interface map 0x004365B0
//   (PeekTC is expanded), CTCHeroAttachableAppearanceModifiers::IsNaked 0x00706290.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_PLAYER
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CGameScriptInterface.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_ISNAKED
#include "engine/CTCHeroAttachableAppearanceModifiers.h"

bool CGameScriptInterface::IsHeroNaked() const
{
    const CThing* hero = PlayerManager->GetMainPlayer().GetPControlledCreature();
    if (hero && !hero->IsDead()) {
        const CTCHeroAttachableAppearanceModifiers* modifiers;
        if (hero->PeekTC(TCI_HERO_ATTACHABLE_APPEARANCE_MODIFIERS, &modifiers))
            return modifiers->IsNaked();
    }
    return false;
}
