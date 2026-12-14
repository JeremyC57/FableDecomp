// Leaf: ?AddTattooToHero@CGameScriptInterface@@UBEXABVCCharString@@@Z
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
#define FABLE_RETAIL_CTHINGOBJECT_CREATE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_DISPLAYENGINE
#define FABLE_RETAIL_CDISPLAYENGINE_GET3DENGINE
#define FABLE_RETAIL_CTCHEROMORPH
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_HERO_MORPH_SERIALISE_PASS29
#define FABLE_RETAIL_SCRIPT_HERO_TATTOO_PASS33
#include "engine/CGameScriptInterface.h"
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CPlayerManager.h"
#include "engine/CPlayer.h"
#include "engine/CThing.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CThingObject.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CMainGameComponent.h"
#include "engine/CDisplayEngine.h"
#include "engine/CTCHeroMorph.h"

void CGameScriptInterface::AddTattooToHero(const CCharString& name) const
{
    long index = CMainGameComponent::Get()->PeekDefinitionManager().GetDefGlobalIndexFromName(name);
    if (index <= 0)
        return;
    CThing* hero = PlayerManager->GetMainPlayer().GetPControlledCreature();
    if (!hero || hero->IsDead())
        return;
    C3DVector offset = hero->GetPhysicsTC()->GetFacingVector() * 2.0f;
    C3DVector position = hero->GetPos() + offset;
    CThingObject* tattoo;
    {
        CCharString scriptName("");
        tattoo = CThingObject::Create(index, position, hero->GetPlayerNumber(), 0, 0, scriptName);
    }
    if (!tattoo || tattoo->IsDead())
        return;
    CTCHeroMorph* morph;
    if (hero->GetTC(TCI_APPEARANCE_MORPH, &morph)) {
        morph->AddTattoo(*tattoo);
        if (!hero->IsDead() && hero->GetTC(TCI_APPEARANCE_MORPH, &morph))
            morph->UploadTextureMorphsToEngine(CMainGameComponent::Get()->GetDisplayEngine().Get3DEngine(), 0, false, 0.0f);
    }
    tattoo->Kill(false);
}
